#include <ros/ros.h>
#include <wsg_50_common/Cmd.h>

class LinearMotionController {
private:
    ros::NodeHandle nh_;
    ros::Publisher cmd_pub_;
    
    double min_position_;
    double max_position_;
    double speed_;
    double rate_;
    
public:
    LinearMotionController() : nh_("~") {
        cmd_pub_ = nh_.advertise<wsg_50_common::Cmd>("/wsg_50_driver/goal_position", 1);
        
        nh_.param("min_position", min_position_, 0.0);
        nh_.param("max_position", max_position_, 20.0);
        nh_.param("speed", speed_, 200.0);
        nh_.param("rate", rate_, 10.0);
        
        ROS_INFO("Linear Motion Controller initialized");
        ROS_INFO("Min position: %.2f mm", min_position_);
        ROS_INFO("Max position: %.2f mm", max_position_);
        ROS_INFO("Speed: %.2f mm/s", speed_);
        ROS_INFO("Rate: %.2f Hz", rate_);
    }
    
    void run() {
        ros::Rate loop_rate(rate_);
        bool moving_forward = true;
        double current_position = min_position_;
        
        while (ros::ok()) {
            wsg_50_common::Cmd cmd;
            cmd.mode = "";
            cmd.pos = current_position;
            cmd.speed = speed_;
            
            cmd_pub_.publish(cmd);
            
            ROS_DEBUG("Publishing position: %.2f mm", current_position);
            
            if (moving_forward) {
                current_position = max_position_;
                moving_forward = false;
            } else {
                current_position = min_position_;
                moving_forward = true;
            }
            
            loop_rate.sleep();
        }
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "linear_motion_node");
    
    LinearMotionController controller;
    controller.run();
    
    return 0;
}