#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

// Fill the fisheye image with rows of zeros to get a full circle aperture
inline void fisheyeImageFiller(Mat &img, int headRows, int tailRows) {
    Mat headFiller = Mat::zeros(headRows, img.cols, CV_8UC3);
    Mat tailFiller = Mat::zeros(tailRows, img.cols, CV_8UC3);
    vconcat(headFiller, img, img);
    vconcat(img, tailFiller, img);
}

inline void cropAndResize(Mat &img, int startingCol, Size newSize) {
    img = img(Rect(startingCol, 0, img.rows, img.rows));
    resize(img, img, newSize);
}

// 2 raw captured fisheye images to dual fisheye image.
Mat fisheyeImagesPreprocessing(Mat &imgL, Mat &imgR, int headRowsL, int tailRowsL, int headRowsR, int tailRowsR,
                               int startingColL, int startingColR, Size newSize) {
    fisheyeImageFiller(imgL, headRowsL, tailRowsL);
    fisheyeImageFiller(imgR, headRowsR, tailRowsR);
    cropAndResize(imgL, startingColL, newSize);
    cropAndResize(imgR, startingColR, newSize);
    Mat dualFisheyeImage;
    hconcat(imgL, imgR, dualFisheyeImage);
    return dualFisheyeImage;
}

//int main() {
//    Mat imgL = imread("/home/lead/Documents/Code/C++/OpenGL/Skybox/data/cam1.jpg");
//    Mat imgR = imread("/home/lead/Documents/Code/C++/OpenGL/Skybox/data/cam2.jpg");
////    fisheyeImageFiller(imgL, 0, 116);
////    fisheyeImageFiller(imgR, 116, 0);
////    cropAndResize(imgL, 393, Size(960, 960));
////    cropAndResize(imgR, 357, Size(960, 960));
////    Mat dualFisheyeImage = fisheyeImagesPreprocessing(imgL, imgR, 0, 116, 116,
////                                                      0, 393, 357, Size(960, 960));
//    Mat dualFisheyeImage = fisheyeImagesPreprocessing(imgL, imgR, 0, 77, 77, 0,
//                                         262, 238, Size(960, 960));
//    imwrite("../../data/L.jpg", imgL);
//    imwrite("../../data/R.jpg", imgR);
//    imwrite("../../data/dualFisheye.jpg", dualFisheyeImage);
//}