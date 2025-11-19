
#include <iostream>
#include <cmath>
using namespace std;
class Point3D {
private:
	double x0;
	double y0;
	double z0;
public:
	Point3D();
	Point3D(double x, double y, double z);
	double distance(Point3D other);
	void move(double dx, double dy, double dz);
	void rotate();
};

Point3D::Point3D(){
		x0 = 0;
		y0 = 0;
		z0 = 0;
};
Point3D::Point3D(double x, double y, double z){
		x0 = x;
		y0 = y;
		z0 = z;
};
double Point3D::distance(Point3D other){
		double x1 = (x0-other.x0)*(x0-other.x0);
		double y1 = (y0-other.y0)*(y0-other.y0);
		double z1 = (z0-other.z0)*(z0-other.z0);
		double ds;
		ds = sqrt(x1+y1+z1);
		return ds;
};
void Point3D::move(double dx, double dy, double dz){
		x0 += dx;
		y0 += dy;
		z0 += dz;
};
void Point3D::rotate(){
	if (x0 * y0 > 0){
		double temp = x0;
			x0 = -y0;
		y0 = temp;
	}
	else if (x0*y0 < 0){
		double temp = x0;
		x0 =  -y0;
		y0 = temp;
	}
	else if (y0 == 0){
		y0 = x0;
		x0 = 0;
	}
	else if (x0 == 0){
		x0 = -y0;
		y0 = 0;
	}
};
