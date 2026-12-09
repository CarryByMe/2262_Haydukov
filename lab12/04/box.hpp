#include <iostream>

class box {
private:
    double length;
    double width;
    double height;
    static int count; 

public:

    box(double l, double w, double h) :
	 length(l), width(w), height(h) {
        count++;
    }

    double volume();
    double surface();
	void addr();
    
    
};


int box::count = 0;


double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + width * height + length * height);
}

void box::addr(){
	std::cout << this  << " " << this + 1<< std::endl;
	std::cout << &length << std::endl;
	std::cout << &width  << std::endl;
	std::cout << &height << std::endl;
	std::cout << &count << std::endl;

}