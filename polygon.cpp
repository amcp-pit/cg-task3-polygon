
#include <iostream>
#include "rgbimage.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        return 1;
    }

    std::ifstream inFile(argv[1]);
    if (!inFile) {
        return 2;
    }

    try {
        unsigned int width, height;
        inFile >> width >> height;

        RGB color;
        inFile >> color.Red >> color.Green >> color.Blue;

        const int MAX = 1000;
        int x[MAX], y[MAX];
        int n = 0;

        
        while (n < MAX && inFile >> x[n] >> y[n]) {
            n++;
        }

        rgbImg img(width, height);

        
        for (int row = 0; row < (int)height; row++) {
            double intersections[MAX];
            int count = 0;

            
            for (int i = 0; i < n; i++) {
                int j = (i + 1) % n;

                if (y[i] == y[j]) {
                    continue;
                }

                if (row >= (y[i] < y[j] ? y[i] : y[j]) &&
                    row < (y[i] > y[j] ? y[i] : y[j])) {

                    double crossX = x[i] +
                        (double)(row - y[i]) * (x[j] - x[i]) /
                        (y[j] - y[i]);

                    intersections[count] = crossX;
                    count++;
                }
            }

            
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if (intersections[i] > intersections[j]) {
                        double temp = intersections[i];
                        intersections[i] = intersections[j];
                        intersections[j] = temp;
                    }
                }
            }

            
            for (int i = 0; i + 1 < count; i += 2) {
                int left = (int)intersections[i];
                int right = (int)intersections[i + 1];

                if (left < 0) left = 0;
                if (right >= (int)width) right = width - 1;

                for (int col = left; col <= right; col++) {
                    img.get(col, row) = color;
                }
            }
        }

        img.save(argv[2]);
    }
    catch (std::exception& e) {
        std::cout << "Error. " << e.what() << std::endl;
    }
    catch (...) {
        std::cout << "Unknown error." << std::endl;
    }

    inFile.close();
    return 0;
}
