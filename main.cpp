#include <iostream>
#include <string>
#include <iomanip>
#include <opencv2/opencv.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error: Invalid arguments." << std::endl;
        std::cerr << "Usage: ./VideoPlayer <path_to_video.avi>" << std::endl;
        return -1;
    }

    std::string videoPath = argv[1];
    cv::VideoCapture cap(videoPath);

    if (!cap.isOpened()) {
        std::cerr << "Error: Could not open video file: " << videoPath << std::endl;
        return -1;
    }

    const int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
    const double fps = cap.get(cv::CAP_PROP_FPS);

    std::cout << "Successfully opened video." << std::endl;
    std::cout << "  Path: " << videoPath << std::endl;
    std::cout << "  Total Frames: " << totalFrames << std::endl;
    std::cout << "  FPS: " << std::setprecision(2) << std::fixed << fps << std::endl;
    std::cout << "\nControls:" << std::endl;
    std::cout << "  [Space]  Play/Pause" << std::endl;
    std::cout << "  [d] or [.] Next Frame" << std::endl;
    std::cout << "  [a] or [,] Prev Frame" << std::endl;
    std::cout << "  [q] or [ESC] Quit" << std::endl;

    std::string windowName = "vMix C++ Player | " + videoPath;
    cv::namedWindow(windowName, cv::WINDOW_AUTOSIZE);

    int currentFrame = 0;
    cv::createTrackbar("Frame", windowName, &currentFrame, totalFrames - 1);

    cv::Mat frame;
    bool isPlaying = false;
    int delay = 0;

    while (true) {
        int oldFrame = currentFrame;
        
        if (isPlaying) {
            bool success = cap.read(frame);
            if (!success) {
                std::cout << "End of video. Pausing." << std::endl;
                isPlaying = false;
                delay = 0;
                currentFrame = totalFrames - 1;
            } else {
                currentFrame++;
            }
        }

        int key = cv::waitKey(delay);

        if (key == 'q' || key == 27) {
            std::cout << "Quitting." << std::endl;
            break;
        } 
        else if (key == ' ') {
            isPlaying = !isPlaying;
            delay = isPlaying ? static_cast<int>(1000.0 / fps) : 0;
            std::cout << (isPlaying ? "Playing" : "Paused") << std::endl;
        } 
        else if (!isPlaying) {
            if (key == 'd' || key == '.') {
                currentFrame++;
            } else if (key == 'a' || key == ',') {
                currentFrame--;
            }
        }

        currentFrame = std::max(0, std::min(currentFrame, totalFrames - 1));

        if (currentFrame != oldFrame || !frame.data) {
            if (!isPlaying) {
                cap.set(cv::CAP_PROP_POS_FRAMES, currentFrame);
                cap.read(frame);
            }
        }

        cv::setTrackbarPos("Frame", windowName, currentFrame);

        if (frame.empty()) {
            std::cerr << "Error: Read empty frame at position " << currentFrame << std::endl;
            frame = cv::Mat::zeros(cap.get(cv::CAP_PROP_FRAME_HEIGHT), cap.get(cv::CAP_PROP_FRAME_WIDTH), CV_8UC3);
        }
        cv::imshow(windowName, frame);
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
