#include <opencv2/opencv.hpp>
#include <fstream>
#include <filesystem>

using namespace std;
using namespace cv;

Mat loadMappingTable(filesystem::path &&filename) {
    // Open the file
    ifstream file(filename);
    if (!file.is_open())
        throw runtime_error("Failed to open " + filename.string());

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
    vector<int> data(rows * cols);
    int nRow(0);
    for (string line; getline(file, line); ++nRow) {
        istringstream iss(line);
        for (int nCol = 0; nCol < cols; ++nCol)
            iss >> data[nRow * cols + nCol];
    }
    Mat mappingTable(rows, cols, CV_32S, data.data());
    mappingTable.convertTo(mappingTable, CV_32F);

    return mappingTable;
}

pair<Mat, Mat> loadXYMappingTables(filesystem::path &&mappingTableDir) {
    Mat xMap = loadMappingTable(mappingTableDir / "xmap.txt");
    Mat yMap = loadMappingTable(mappingTableDir / "ymap.txt");
    return pair<Mat, Mat>{xMap, yMap};
}

//int main() {
////    Mat xMap = loadMappingTable("/home/lead/Documents/Code/MATLAB/fisheye2epr/xmap.txt");
////    Mat yMap = loadMappingTable("/home/lead/Documents/Code/MATLAB/fisheye2epr/ymap.txt");
//    Mat img = imread("/home/lead/Downloads/ffmpeg-git-amd64-static/ffmpeg-git-20240629-amd64-static/0.jpg");
//    Mat result;
//    filesystem::path mappingTableDir("/home/lead/Documents/Code/MATLAB/fisheye2epr");
//    pair<Mat, Mat> mappingTables = loadXYMappingTables(std::move(mappingTableDir));
//
//    remap(img, result, mappingTables.first, mappingTables.second, INTER_NEAREST);
//    imshow("", result);
//    waitKey();
//}