import random
from math import sin, cos, pi, log
from tkinter import *

CANVAS_WIDTH = 640  
CANVAS_HEIGHT = 480  
CANVAS_CENTER_X = CANVAS_WIDTH / 2  
CANVAS_CENTER_Y = CANVAS_HEIGHT / 2  
IMAGE_ENLARGE = 11  
HEART_COLOR = "#f76070"

click_count = 0
explode_frame = 0


def heart_function(t, shrink_ratio: float = IMAGE_ENLARGE):
    x = 16 * (sin(t) ** 3)
    y = -(13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t))

    x *= shrink_ratio
    y *= shrink_ratio

    x += CANVAS_CENTER_X
    y += CANVAS_CENTER_Y

    return int(x), int(y)


def scatter_inside(x, y, beta=0.15):
    ratio_x = - beta * log(random.random())
    ratio_y = - beta * log(random.random())

    dx = ratio_x * (x - CANVAS_CENTER_X)
    dy = ratio_y * (y - CANVAS_CENTER_Y)

    return x - dx, y - dy


def shrink(x, y, ratio):
    force = -1 / (((x - CANVAS_CENTER_X) ** 2 + (y - CANVAS_CENTER_Y) ** 2) ** 0.6)
    dx = ratio * force * (x - CANVAS_CENTER_X)
    dy = ratio * force * (y - CANVAS_CENTER_Y)
    return x - dx, y - dy


def curve(p):
    return 2 * (2 * sin(4 * p)) / (2 * pi)


class Heart:

    def __init__(self, generate_frame=20):
        self._points = set()
        self._edge_diffusion_points = set()
        self._center_diffusion_points = set()
        self.all_points = {}
        self.build(2000)

        self.generate_frame = generate_frame
        for frame in range(generate_frame):
            self.calc(frame)

    def build(self, number):
        for _ in range(number):
            t = random.uniform(0, 2 * pi)
            x, y = heart_function(t)
            self._points.add((x, y))

        for _x, _y in list(self._points):
            for _ in range(3):
                x, y = scatter_inside(_x, _y, 0.05)
                self._edge_diffusion_points.add((x, y))

        point_list = list(self._points)
        for _ in range(4000):
            x, y = random.choice(point_list)
            x, y = scatter_inside(x, y, 0.17)
            self._center_diffusion_points.add((x, y))

    @staticmethod
    def calc_position(x, y, ratio):
        force = 1 / (((x - CANVAS_CENTER_X) ** 2 + (y - CANVAS_CENTER_Y) ** 2) ** 0.520)

        dx = ratio * force * (x - CANVAS_CENTER_X) + random.randint(-1, 1)
        dy = ratio * force * (y - CANVAS_CENTER_Y) + random.randint(-1, 1)

        return x - dx, y - dy

    def calc(self, generate_frame):
        ratio = 10 * curve(generate_frame / 10 * pi)

        halo_radius = int(4 + 6 * (1 + curve(generate_frame / 10 * pi)))
        halo_number = int(3000 + 4000 * abs(curve(generate_frame / 10 * pi) ** 2))

        all_points = []

        heart_halo_point = set()
        for _ in range(halo_number):
            t = random.uniform(0, 2 * pi)
            x, y = heart_function(t, shrink_ratio=11.6)
            x, y = shrink(x, y, halo_radius)

            if (x, y) not in heart_halo_point:
                heart_halo_point.add((x, y))
                x += random.randint(-14, 14)
                y += random.randint(-14, 14)
                size = random.choice((1, 2, 2))
                all_points.append((x, y, size))

        for x, y in self._points:
            x, y = self.calc_position(x, y, ratio)
            size = random.randint(1, 3)
            all_points.append((x, y, size))

        for x, y in self._edge_diffusion_points:
            x, y = self.calc_position(x, y, ratio)
            size = random.randint(1, 2)
            all_points.append((x, y, size))

        for x, y in self._center_diffusion_points:
            x, y = self.calc_position(x, y, ratio)
            size = random.randint(1, 2)
            all_points.append((x, y, size))

        self.all_points[generate_frame] = all_points

    def render(self, canvas, frame, explode_ratio=0):
        pts = self.all_points[frame % self.generate_frame]

        for x, y, size in pts:
            dx = x - CANVAS_CENTER_X
            dy = y - CANVAS_CENTER_Y

            if explode_ratio > 0:
                dist = (dx**2 + dy**2) ** 0.5 + 0.1
                force = explode_ratio * 120  # 💥 tăng lực cho rõ

                x = x + dx/dist * force
                y = y + dy/dist * force

            canvas.create_rectangle(
                x, y, x + size, y + size,
                width=0, fill=HEART_COLOR
            )


def draw(main, canvas, heart, frame=0):
    global click_count, explode_frame

    canvas.delete('all')

    mode = click_count % 3

    # 🐢 chậm
    if mode == 1:
        heart.render(canvas, frame // 2)
        main.after(160, draw, main, canvas, heart, frame + 1)

    # ⚡ nhanh
    elif mode == 2:
        heart.render(canvas, frame * 2)
        main.after(60, draw, main, canvas, heart, frame + 1)

    # 💥 nổ
    elif mode == 0 and click_count != 0:
        explode_frame += 1

        if explode_frame < 15:
            heart.render(canvas, frame, explode_frame / 10)

        elif explode_frame < 30:
            heart.render(canvas, frame, (30 - explode_frame) / 10)

        else:
            explode_frame = 0
            click_count += 1  # quay lại chậm

        main.after(50, draw, main, canvas, heart, frame + 1)

    else:
        main.after(100, draw, main, canvas, heart, frame + 1)


def on_click(event):
    global click_count, explode_frame
    click_count += 1
    explode_frame = 0


if __name__ == '__main__':
    root = Tk()
    canvas = Canvas(root, bg='black',
                    height=CANVAS_HEIGHT,
                    width=CANVAS_WIDTH)
    canvas.pack()

    canvas.bind("<Button-1>", on_click)

    heart = Heart()
    draw(root, canvas, heart)

    root.mainloop()