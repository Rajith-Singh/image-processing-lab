#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>


using namespace std;
using namespace cv;
int main(int argc, char*argv[]){
	Mat img = imread("lena.png");
	if (!img.data) {
		cout << "Could not load the image" << endl;
		waitKey(0);
		return -1;
	}
	else {
		cout << "Image is loaded" << endl;
	}

	namedWindow("My Image", WINDOW_AUTOSIZE);
	imshow("My Image", img);
	waitKey(0);
	destroyAllWindows();

	return 0;
}


