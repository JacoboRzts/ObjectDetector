#ifndef FEATURES_H
#define FEATURES_H

#include <opencv2/features2d.hpp>

using namespace cv;
using namespace std;

class Features {
public:
  /**
   * Get the keypoints of an image or images, using a selected algorithm and
   * descriptor.
   * Detector: FAST, ORB, SIFT
   * Descriptors: ORB, SIFT
   */
  static vector<Mat> extract(Ptr<Feature2D> detector, Ptr<Feature2D> descriptor, vector<Mat> images){
    vector<Mat> descriptors;
    for(Mat image: images){
      vector<KeyPoint> kps; 
      Mat desc;
      detector->detect(image, kps, noArray());
      descriptor->compute(image, kps, desc);
      descriptors.push_back(desc);
    }
    return descriptors;
  }

  /**
   * Get the keypoints of an image or images, using a selected algorithm and
   * descriptor.
   * Detector: FAST, ORB, SIFT
   * Descriptors: ORB, SIFT
   */
  static Mat extract(Ptr<Feature2D> detector, Ptr<Feature2D> descriptor, Mat image){
    vector<KeyPoint> keypoints;
    Mat descriptors;
    detector->detect(image, keypoints, noArray());
    descriptor->compute(image, keypoints, descriptors);
    return descriptors;
  }

  /**
  * Compare the target image's descriptors with N references descriptors 
  * and give the index of the best match or -1 if no one is hover the 
  * umbral. 
  */
  static int compare(vector<Mat> reference_descriptors, Mat target_descriptor, int threshold, float scalar, bool use_sift){
    BFMatcher matcher( use_sift ? NORM_L2 : NORM_HAMMING);  
    vector<int> match_list;
    int best_idx = -1; 
    int best_val = 0;
    for(const Mat& reference_descriptor: reference_descriptors){
      vector<vector<DMatch>> matches;
      matcher.knnMatch(reference_descriptor, target_descriptor, matches, 2);
      vector<DMatch> good_match;
      for(const vector<DMatch>& pair : matches){
        if (pair.size() == 2 && pair[0].distance < scalar * pair[1].distance){
          good_match.push_back(pair[0]);
        }
      }
      match_list.push_back(good_match.size());
    }
    best_idx = max_element(match_list.begin(), match_list.end()) - match_list.begin();
    if (match_list[best_idx] < threshold) return -1;
    return best_idx;
  }
};

#endif

