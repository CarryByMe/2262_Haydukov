class Point:
    count = 0
    def __init__(self, x, y):
        Point.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P'+str(self.num) + "(" + str(self.x) + "," + str(self.y) + ")"

class Rectangle:
    count = 0
    def __init__(self, x, y):
        Rectangle.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'R'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"

a = Point(0, 10)
b = Point(10, 0)
r = Rectangle(a, b)
print(r)
print(r.__dict__, r.__class__)
