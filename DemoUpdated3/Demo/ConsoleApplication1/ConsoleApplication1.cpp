#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>


using namespace std;
using namespace cv;
int main(int argc, char*argv[]){
	Mat img = imread(argv[1], IMREAD_COLOR);
	if (!img.data) {
		cout << "Could not load the image" << endl;
		waitKey(0);
		return -1;
	}
	else {
		cout << "Image is loaded" << endl;
	}

	img.at<Vec3b>(2, 44)[0] = 0;
	img.at<Vec3b>(2, 44)[1] = 0;
	img.at<Vec3b>(2, 44)[2] = 0;

	int b = img.at<Vec3b>(3, 45)[0];
	int g = img.at<Vec3b>(3, 45)[1];
	int r = img.at<Vec3b>(3, 45)[2];

	Vec3b d1 = img.at<Vec3b>(0, 0);
	cout << (int)d1[1] << endl;
	cout << (int)img.ptr<uchar>(0, 0)[1] << endl;
	cout << "Red:" << r << "\n" << "Greeen:" << g << "\n" << "Blue:" << b << "\n" << endl;

	namedWindow("My Image", WINDOW_AUTOSIZE);
	imshow("My Image", img);
	waitKey(0);
	destroyAllWindows();

	return 0;
}


