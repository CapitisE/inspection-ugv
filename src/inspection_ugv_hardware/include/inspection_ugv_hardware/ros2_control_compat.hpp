// Which ros2_control hardware API this build uses.
#ifndef INSPECTION_UGV_HARDWARE__ROS2_CONTROL_COMPAT_HPP_
#define INSPECTION_UGV_HARDWARE__ROS2_CONTROL_COMPAT_HPP_

#if __has_include("hardware_interface/version.h")
#  include "hardware_interface/version.h"
#endif

#ifdef HARDWARE_INTERFACE_VERSION_GTE
#  define INSPECTION_UGV_RC_GTE(a, b, c) HARDWARE_INTERFACE_VERSION_GTE(a, b, c)
#else
#  define INSPECTION_UGV_RC_GTE(a, b, c) 0
#endif

#ifndef INSPECTION_UGV_HANDLE_API
#  if INSPECTION_UGV_RC_GTE(4, 40, 0)
#    define INSPECTION_UGV_HANDLE_API 1
#  else
#    define INSPECTION_UGV_HANDLE_API 0
#  endif
#endif

#if INSPECTION_UGV_RC_GTE(4, 34, 0)
#  define INSPECTION_UGV_PARAMS_INIT 1
#else
#  define INSPECTION_UGV_PARAMS_INIT 0
#endif

#endif  // INSPECTION_UGV_HARDWARE__ROS2_CONTROL_COMPAT_HPP_
