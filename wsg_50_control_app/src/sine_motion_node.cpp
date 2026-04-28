#include <ros/ros.h>
#include <wsg_50_common/Cmd.h>
#include <wsg_50_common/Status.h>
#include <cmath>

class SineMotionController {
private:
    ros::NodeHandle nh_;
    ros::Publisher cmd_pub_;
    ros::Subscriber status_sub_;
    
    double amplitude_;
    double frequency_;
    double offset_;
    double rate_;
    
    double current_width_;
    bool position_reached_;
    bool started_sine_motion_;
    int initial_cmd_count_;
    bool initial_wait_logged_;
    
    void statusCallback(const wsg_50_common::Status::ConstPtr& msg) {
        current_width_ = msg->width;
        
        if (!started_sine_motion_) {
            double error = std::abs(current_width_ - offset_);
            if (error < 1.0) {
                position_reached_ = true;
                ROS_INFO("Initial position reached: %.2f mm", current_width_);
            }
        }
    }
    
public:
    SineMotionController() : nh_("~") {
        cmd_pub_ = nh_.advertise<wsg_50_common::Cmd>("/wsg_50_driver/goal_position", 1);
        status_sub_ = nh_.subscribe("/wsg_50_driver/status", 1, &SineMotionController::statusCallback, this);
        
        nh_.param("amplitude", amplitude_, 5.0);
        nh_.param("frequency", frequency_, 0.5);
        nh_.param("offset", offset_, 50.0);
        nh_.param("rate", rate_, 30.0);
        
        current_width_ = 0.0;
        position_reached_ = false;
        started_sine_motion_ = false;
        initial_cmd_count_ = 0;
        initial_wait_logged_ = false;
        
        ROS_INFO("Sine Motion Controller initialized");
        ROS_INFO("Amplitude: %.2f mm", amplitude_);
        ROS_INFO("Frequency: %.2f Hz", frequency_);
        ROS_INFO("Offset: %.2f mm", offset_);
        ROS_INFO("Speed range: 5.0 - 400.0 mm/s (dynamic)");
        ROS_INFO("Rate: %.2f Hz", rate_);
    }
    
    void run() {
        ros::Rate loop_rate(rate_);
        
        double start_time = 0.0;
        double min_speed = 5.0;
        double max_speed = 400.0;
        
        while (ros::ok()) {
            ros::spinOnce();
            
            if (!started_sine_motion_) {
                if (initial_cmd_count_ < 10) {
                    wsg_50_common::Cmd cmd;
                    cmd.mode = "";
                    cmd.pos = offset_;
                    cmd.speed = 400.0;

                    cmd_pub_.publish(cmd);
                    initial_cmd_count_ += 1;

                    ROS_INFO("Moving to initial position: %.2f mm, current: %.2f mm", 
                             offset_, current_width_);
                } else if (!initial_wait_logged_) {
                    ROS_INFO("Initial commands sent, waiting for position reach...");
                    initial_wait_logged_ = true;
                }
                
                if (position_reached_) {
                    started_sine_motion_ = true;
                    start_time = ros::Time::now().toSec();
                    ROS_INFO("Starting sine motion...");
                }
            } else {
                double current_time = ros::Time::now().toSec() - start_time;
                double phase = 2.0 * M_PI * frequency_ * current_time;
                
                double position = offset_ + amplitude_ * sin(phase);
                
                double current_speed = amplitude_ * 2.0 * M_PI * frequency_ * cos(phase);
                
                current_speed = std::abs(current_speed);
                current_speed = std::max(min_speed, std::min(max_speed, current_speed));
                
                wsg_50_common::Cmd cmd;
                cmd.mode = "";
                cmd.pos = position;
                cmd.speed = current_speed * 2.5;
                
                cmd_pub_.publish(cmd);
                
                ROS_DEBUG("Publishing position: %.2f mm, speed: %.2f mm/s", position, current_speed);
            }
            
            loop_rate.sleep();
        }
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "sine_motion_node");
    
    SineMotionController controller;
    controller.run();
    
    return 0;
}