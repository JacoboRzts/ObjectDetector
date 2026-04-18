#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <filesystem>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

namespace Utils {
  /**
   * Get the images and names under the path directory,
   */ 
  static void getData(std::string path, std::vector<cv::Mat>& images, std::vector<std::string>& names, float scale){
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(path)) {
      std::string name = entry.path().filename().string();
      names.push_back(name.substr(0, name.find('.')));
      cv::Mat image = imread(path + name, cv::IMREAD_GRAYSCALE);
      if (image.empty()) {
        std::cerr << "Error the image vector provided at " << path + name << " is empty." << std::endl;
      } else {
        cv::Size size( std::round(image.cols * scale), std::round(image.rows * scale) );
        cv::resize(image, image, size);
        images.push_back(image);
      }
    }
  }
 
  /**
  * Configure the camera to clean the interface and set the frame and window size
  */ 
  static void setCameraParameters(cv::VideoCapture cap, std::string winname, int w, int h){
    cap.set(cv::CAP_PROP_FRAME_WIDTH,  w);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, h);
    cv::namedWindow(winname, cv::WINDOW_GUI_NORMAL);
    cv::resizeWindow(winname, w, h);
  }
};

#endif
