#include <opencv2/opencv.hpp>

#include "PhotoAnalyzer.hpp"

#include <filesystem>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

namespace fs = std::filesystem;
enum class Grade
{
  A,
  B,
  C
};

struct Photo
{
  fs::path path;
  double sharpness = 0.0;
  double brightness = 0.0;
  std::uintmax_t size = 0;
  Grade grade = Grade::C;
};

bool isImageFile(const fs::path& path)
{
  std::string ext = path.extension().string();
  std::transform(ext.begin(), ext.end(), ext.begin(), 
    [](unsigned char c) {
      return static_cast<char>(std::tolower(c));
    }
  );
  if(ext != ".jpg" &&
    ext != ".png" &&
    ext != ".jpeg") 
  {
    return false;
  }
  return true;
}

Grade calGrade(Photo photo) 
{
  if(photo.size > 5'000'000) return Grade::A;
  else if(photo.size > 1'000'000) return Grade::B;
  else return Grade::C;
}

std::ostream& operator<<(std::ostream& os, Grade grade)
{
    switch (grade)
    {
        case Grade::A:
            return os << "A";

        case Grade::B:
            return os << "B";

        case Grade::C:
            return os << "C";
    }

    return os << "?";
}

int main() 
{
  const fs::path path = R"(C:\Users\USER\Pictures\Screenshots\aaaa.png)";
  PhotoAnalyzer analyzer;

  if(!analyzer.load(path))
  {
    std::cout << "image load failed\n";
    return 1;
  }

  std::cout << "width: " << analyzer.width() << '\n';
  std::cout << "height: " << analyzer.height() << '\n';
  std::cout << "channels: " << analyzer.channels() << '\n';

  if(!analyzer.toGray())
  {
    std::cout << "grayscale failed\n";
    return 1;
  }

  std::cout << "grayscale success\n";

  std::cout << "sharpness: " << analyzer.sharpness() << std::endl;

  return 0;
}