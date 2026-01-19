#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

inline void
capture_images(VideoCapture &streamLeft, VideoCapture &streamRight, pair<Mat, Mat> &dualFisheyeImages) {
    streamLeft.read(dualFisheyeImages.first);
    streamRight.read(dualFisheyeImages.second);
}


//int main() {
//    VideoCapture stream1(0);
//    VideoCapture stream2(2);
//    if (!stream1.isOpened())
//        cout << "Cannot open camera 1";
//    if (!stream2.isOpened())
//        cout << "Cannot open camera 2";
//
////    stream1.set(CAP_PROP_FRAME_WIDTH, 1280);
////    stream1.set(CAP_PROP_FRAME_HEIGHT, 720);
//    stream2.set(CAP_PROP_FRAME_WIDTH, 1280);
//    stream2.set(CAP_PROP_FRAME_HEIGHT, 720);
//
//    pair<Mat, Mat> dualFisheyeImages;
//
////    imwrite("../../data/cam1.jpg",dualFisheyeImages.first);
////    imwrite("../../data/cam2.jpg",dualFisheyeImages.second);
//    while (true) {
//        capture_images(stream1, stream2, dualFisheyeImages);
//        imshow("cam1", dualFisheyeImages.first);
//        imshow("cam2", dualFisheyeImages.second);
//        if (waitKey(30) >= 0)
//            break;
//    }
//    return 0;
//}