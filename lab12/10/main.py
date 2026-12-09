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

class Segment:
    count = 0
    def __init__(self, x, y):
        Segment.count+= 1;
        self.num = self.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'S'+str(self.num) + "[" + str(self.x) + "," + str(self.y) + "]"
    def length(self):
        return ((self.y.x - self.x.x)**2 + (self.y.y - self.x.y)**2)**0.5

a = Point(0, 0)
b = Point(3, 4)
r = Rectangle(a, b)
print(r, r.__class__)
print(hasattr(r, 'length'))
r.__class__ = Segment
print(r, r.__class__)
print(r.length())
