#include <iostream>
#include <fstream>
#include <string>
#include <math.h>
#include <vector>
#include <cstdlib>
#include <ctime>

class vector{
  private:
    double x;
    double y;
    double z;

  public:
    vector(double x, double y, double z) : x(x), y(y), z(z) {}
    vector() : x(0), y(0), z(0) {}

    void setx(double a) { x = a; }
    void sety(double b) { y = b; }
    void setz(double c) { z = c; }

    double getx() const { return x;}
    double gety() const { return y;}
    double getz() const { return z;}

    double magnitude()
    {
      return sqrt(x*x + y*y + z*z);
    }

    vector normalize()
    {
      double mag = magnitude();
      if (mag == 0) {
          return vector(0, 0, 0);
      }
      return vector(x/mag, y/mag, z/mag);
    }

    double dotproduct(const vector& other)
    {
      return x*other.x + y*other.y + z*other.z;
    }

    vector crossproduct(const vector& other)
    {
      return vector(y*other.z - z*other.y,
                    z*other.x - x*other.z,
                    x*other.y - y*other.x);
    }

    vector operator+(const vector& other)
    {
      return vector(x + other.x, y + other.y, z + other.z);
    }
    vector operator-(const vector& other)
    {
      return vector(x - other.x, y - other.y, z - other.z);
    }
    vector operator*(double scalar)
    {
      return vector(x * scalar, y * scalar, z * scalar);
    }
    vector operator/(double scalar)
    {
      return vector(x / scalar, y / scalar, z / scalar);
    }
};


struct Color {
  public:
    double r, g, b;
    Color() : r(0), g(0), b(0) {}
    Color(double r, double g, double b) : r(r), g(g), b(b) {}
};

class image{
  private:
    int width;
    int height;
    std::vector<Color> pixels;

  public:
    image(int w, int h) : width(w), height(h), pixels(w * h) {}

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    void setPixel(int x, int y, Color c)
    {
      if (x >= 0 && x < width && y >= 0 && y < height) {
          pixels[y * width + x] = c;
      }
    }

    Color getPixel(int x, int y) const
    {
      return pixels[y * width + x];
    }

    
    void save(std::string filename)
    {
      std::ofstream file(filename);
      file << "P3\n" << width << " " << height << "\n255\n";
      for (int y = 0; y < height; y++) {
          for (int x = 0; x < width; x++) {
              Color c = getPixel(x, y);
              file << (int)(c.r * 255) << " "
                   << (int)(c.g * 255) << " "
                   << (int)(c.b * 255) << "\n";
          }
      }
      file.close();
      std::cout << "Saved " << filename << std::endl;
    }
};


double randomDouble() // random number between 0.0 and 1.0
{
    return rand() / (double)RAND_MAX;
}

Color randomColor()
{
    return Color(randomDouble(), randomDouble(), randomDouble());
}


void makeNoiseImage()
{
    image img(400, 300);
    for (int y = 0; y < img.getHeight(); y++) {
        for (int x = 0; x < img.getWidth(); x++) {
            img.setPixel(x, y, randomColor());
        }
    }
    img.save("random_noise.ppm");
}

void makeCirclesImage()
{
    image img(400, 300);

    for (int i = 0; i < 20; i++) {
        // random center, radius and color for each circle
        double cx = randomDouble() * img.getWidth();
        double cy = randomDouble() * img.getHeight();
        double radius = 10 + randomDouble() * 50;
        Color c = randomColor();

        // color every pixel that is inside the circle
        for (int y = 0; y < img.getHeight(); y++) {
            for (int x = 0; x < img.getWidth(); x++) {
                vector fromCenter(x - cx, y - cy, 0);
                if (fromCenter.magnitude() <= radius) {
                    img.setPixel(x, y, c);
                }
            }
        }
    }
    img.save("random_circles.ppm");
}

int main() {
    srand(time(0));   // different random images every time you run it
    makeNoiseImage();
    makeCirclesImage();
    return 0;
}