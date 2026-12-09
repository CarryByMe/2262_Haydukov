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

def area(self):
    return abs(self.y.x - self.x.x) * abs(self.x.y - self.y.y)

a = Point(0, 10)
b = Point(10, 0)
r = Rectangle(a, b)
print(r)
print(hasattr(r, 'area'))
Rectangle.area = area
print(hasattr(r, 'area'))
print(r.area())
