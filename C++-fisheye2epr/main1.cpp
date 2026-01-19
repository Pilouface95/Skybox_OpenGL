#include <opencv2/opencv.hpp>
#include <fstream>

using namespace std;
using namespace cv;

cv::Mat loadMappingTable(string &&filename) {
    // Open the file
    ifstream file(filename);
    if (!file.is_open())
        throw runtime_error("Failed to open " + filename);

    // Count rows & cols
    int rows(0), cols(0);  // Initialize row and column count
    for (string line; getline(file, line); ++rows) {
        if (!cols) {  // First line: Count the number of columns
            istringstream iss(line);
            int tmp;
            while (iss >> tmp) { ++cols; }
        }
    }
    file.clear();
    file.seekg(0); // back to the beginning of the file

    // Load data
    int data[rows * cols];
    int nRow(0);
    for (string line; getline(file, line); ++nRow) {
        istringstream iss(line);
        for (int nCol = 0; nCol < cols; ++nCol)
            iss >> data[nRow * cols + nCol];
    }
    Mat mappingTable(rows, cols, CV_32S, data);
    mappingTable.convertTo(mappingTable, CV_32F);

    return mappingTable;
}

int main() {
    Mat xMap = loadMappingTable("../data/xmap.txt");
    Mat yMap = loadMappingTable("../data/ymap.txt");
    Mat img = imread("../data/0.jpg");
    Mat result;
    remap(img, result, xMap, yMap, INTER_NEAREST);
    imshow("",result);
    waitKey();
}