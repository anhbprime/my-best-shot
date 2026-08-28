#include "PhotoAnalyzer.hpp"

bool PhotoAnalyzer::load(const std::filesystem::path& path)
{
  image_ = cv::imread(path.string());

  return !image_.empty();
}

bool PhotoAnalyzer::toGray()
{
  if(image_.empty()) return false;

  cv::cvtColor(
    image_,
    gray_,
    cv::COLOR_BGR2GRAY
  );

  return !gray_.empty();
}

double PhotoAnalyzer::sharpness() const
{
  if(gray_.empty())
  {
    return 0.0;
  }

  cv::Mat laplacian;

  cv::Laplacian(
    gray_,
    laplacian,
    CV_64F
  );

  cv::Scalar mean;
  cv::Scalar stddev;

  cv::meanStdDev(
    laplacian,
    mean,
    stddev
  );

  return stddev[0] * stddev[0];
}

int PhotoAnalyzer::channels() const
{
  return image_.channels();
}

int PhotoAnalyzer::width() const
{
  return image_.cols;
}

int PhotoAnalyzer::height() const
{
  return image_.rows;
}