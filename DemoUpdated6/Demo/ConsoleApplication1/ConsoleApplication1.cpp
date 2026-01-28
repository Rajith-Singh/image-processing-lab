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
	int G1 = imgG.at<uchar>(2, 3);	

	Vec3b d1 = img.at<Vec3b>(0, 0);
	cout << (int)d1[1] << endl;
	cout << (int)img.ptr<uchar>(0, 0)[1] << endl;

	cout << "Gray Image Pixel  2,3" << G1 << endl;
	Mat imgGbw = imgG.clone();

	int h = imgG.rows;	// Height
	int w = imgG.cols;	// Width

	int his[256];

	for (int i = 0; i < 256; i++) {
		his[i] = 0;
	}

	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			int bin_i = imgG.at<uchar>(i, j);
			his[bin_i] = his[bin_i] + 1;
		}
	}

	for (int i = 0; i < 256; i++) {
		cout << "Bin" << i << ":" << his[i] << endl;
	}

	//Create an image to display the histogram
	int hist_w = 512;
	int hist_h = 400;
	int bin_w = cvRound((double)hist_w/256);

	//Create a a window to draw the histogram
	Mat histImg(hist_h, hist_w, CV_8UC1, Scalar(0));

	//Find thr maximum number of pixels from histogram array
	int max = his[0];
	for (int i=0; i < 256; i++) {
		if (max < his[i]) {
			max = his[i];
		}

	}

	printf("Max:  % d\n", max);

	//Maximize the histogram array values between 0 and histogeam winddow height
	for (int i = 0; i < 256; i++) {
		his[i] = cvRound((double)his[i] / max * hist_h);
	}

	//Draw the lines on histogram window
	for (int i = 0; i < 256;i++) {
		line(histImg, Point(bin_w * (i), hist_h), Point(bin_w * (i), hist_h - his[i]), Scalar(256), 1, 8, 0);
	}

	// Contrast Stretching
	int Imin = 111;
	int Imax = 239;

	Mat imgCS = imgG.clone();

	for (int i = 0; i < imgG.rows; i++) {
		for (int j = 0; j < imgG.cols; j++) {

			int pixel = imgG.at<uchar>(i, j);

			if (pixel < Imin)
				imgCS.at<uchar>(i, j) = 0;
			else if (pixel > Imax)
				imgCS.at<uchar>(i, j) = 255;
			else
				imgCS.at<uchar>(i, j) =
				(pixel - Imin) * 255 / (Imax - Imin);
		}
	}



	//imshow("Binary Image", imgGbw);



	namedWindow("Original Image", WINDOW_AUTOSIZE);
	//namedWindow("My Gray", WINDOW_AUTOSIZE);
	imshow("Original Image", img);
	//imshow("My Gray", imgG);


	namedWindow("Histograme", WINDOW_AUTOSIZE);
	imshow("Histograme", histImg);

	namedWindow("Contrast Stretched", WINDOW_AUTOSIZE);
	imshow("Contrast Stretched", imgCS);

	waitKey(0);
	destroyAllWindows();

	return 0;
}


