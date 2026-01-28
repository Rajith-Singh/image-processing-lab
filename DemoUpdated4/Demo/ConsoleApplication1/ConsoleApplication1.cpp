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

	Mat imgG; // Creating new Mat Structure for a gray image
	cvtColor(img, imgG, COLOR_BGR2GRAY);


	//img.at<Vec3b>(2, 44)[0] = 0;		// Put a pixel   blue
	//img.at<Vec3b>(2, 44)[1] = 0;		// Put a pixel   green
	//img.at<Vec3b>(2, 44)[2] = 0;		// Put a pixel   red

	//int b = img.at<Vec3b>(3, 45)[0];
	//int g = img.at<Vec3b>(3, 45)[1];
	//int r = img.at<Vec3b>(3, 45)[2];

	int G1 = imgG.at<uchar>(2, 3);	

	Vec3b d1 = img.at<Vec3b>(0, 0);
	cout << (int)d1[1] << endl;
	cout << (int)img.ptr<uchar>(0, 0)[1] << endl;
	//cout << "Red:" << r << "\n" << "Greeen:" << g << "\n" << "Blue:" << b << "\n" << endl;

	cout << "Gray Image Pixel  2,3" << G1 << endl;
	Mat imgGbw = imgG.clone();

	int h = imgG.rows;	// Height
	int w = imgG.cols;	// Width



	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			int PIXEL_VAL = imgGbw.at<uchar>(i, j);
			if (PIXEL_VAL <= 127) {
				imgGbw.at<uchar>(i, j) = 0;
				
			}
			else {
				imgGbw.at<uchar>(i, j) = 255;

			}
		}
	}

	imshow("Binary Image", imgGbw);



	namedWindow("My Image", WINDOW_AUTOSIZE);
	namedWindow("My Gray", WINDOW_AUTOSIZE);
	imshow("My Image", img);
	imshow("My Gray", imgG);
	waitKey(0);
	destroyAllWindows();

	return 0;
}


