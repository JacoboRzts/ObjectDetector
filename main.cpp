#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/features2d.hpp>

#include "src/Features.cpp"
#include "src/Utils.hpp"

using namespace std;
using namespace cv;

const vector<Scalar> colors = {
  Scalar(0, 0, 255),
  Scalar(0, 255, 0),
  Scalar(255, 0, 0)
};

int main() {
  vector<string> names;
  vector<Mat> images;
  string winname = "Camera";
  Mat frame, cframe, frame_descriptors;
  int match;

  // Get the images, names and file paths from the files.
  Utils::getData("data/", images, names, 0.25f); 

  // Descriptors 
  Ptr<FastFeatureDetector> fast = FastFeatureDetector::create(10, true);
  Ptr<ORB> orb = ORB::create();
  Ptr<SIFT> sift = SIFT::create();

  // Select one descriptor and one detector
  Ptr<Feature2D> detector = sift;
  Ptr<Feature2D> descriptor = sift;
  bool using_sift = true;
 
  // Extract the descriptors for each one of the reference images 
  vector<Mat> images_descriptors = Features::extract(detector, descriptor, images); 
  
  VideoCapture cap("video/test.mp4");

  if (!cap.isOpened()) {
    cerr << "Error: Could not open video." << endl;
    return -1;
  }

  int width  = cap.get(CAP_PROP_FRAME_WIDTH);
  int height = cap.get(CAP_PROP_FRAME_HEIGHT);
  double fps = cap.get(CAP_PROP_FPS);

  VideoWriter writer("video/sift.mp4",
                     VideoWriter::fourcc('m','p','4','v'),
                     fps,
                     Size(width, height));

  if (!writer.isOpened()) {
    cerr << "Error: Could not open VideoWriter." << endl;
    return -1;
  }

  double t1 = (double)getTickCount();
 
  while (true) { 
    cap >> frame;

    if (frame.empty()) break;
    // if (waitKey(30) == 'q') break;
    // if (getWindowProperty(winname, WND_PROP_VISIBLE) < 1) break;

    cvtColor(frame, cframe, COLOR_BGR2GRAY);

    frame_descriptors = Features::extract(detector, descriptor, cframe);

    if (frame_descriptors.empty()) {
      imshow(winname, frame);
      continue;  // salta este frame
    }

    match = Features::compare(images_descriptors, 
                              frame_descriptors, 
                              10, 
                              0.6f, 
                              using_sift);
    
    if(match != -1){
      putText(frame, 
              names[match], 
              { 10, 30 }, 
              FONT_HERSHEY_SIMPLEX, 
              0.8, 
              colors[match % colors.size()], 
              2);
    }

    writer.write(frame);
    // imshow(winname, frame);
  }

  double t2 = (double)getTickCount();
  double tiempo = (t2 - t1) / getTickFrequency();

  cout << "Tiempo total: " << tiempo << " segundos" << endl;

  writer.release();
  cap.release();

  return 0;
}
