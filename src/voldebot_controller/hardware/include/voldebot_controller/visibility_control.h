#ifndef VISIBILITY_CONTROL_H_
#define VISIBILITY_CONTROL_H_

#if defined _WIN32 || defined __CYGWIN__
#ifdef __GNUC__
#define VOLDEBOT_CONTROLLER_EXPORT __attribute__((dllexport))
#define VOLDEBOT_CONTROLLER_IMPORT __attribute__((dllimport))
#else
#define VOLDEBOT_CONTROLLER_EXPORT __declspec(dllexport)
#define VOLDEBOT_CONTROLLER_IMPORT __declspec(dllimport)
#endif
#ifdef VOLDEBOT_CONTROLLER_BUILDING_DLL
#define VOLDEBOT_CONTROLLER_PUBLIC VOLDEBOT_CONTROLLER_EXPORT
#else
#define VOLDEBOT_CONTROLLER_PUBLIC VOLDEBOT_CONTROLLER_IMPORT
#endif
#define VOLDEBOT_CONTROLLER_PUBLIC_TYPE VOLDEBOT_CONTROLLER_PUBLIC
#define VOLDEBOT_CONTROLLER_LOCAL
#else
#define VOLDEBOT_CONTROLLER_EXPORT __attribute__((visibility("default")))
#define VOLDEBOT_CONTROLLER_IMPORT
#if __GNUC__ >= 4
#define VOLDEBOT_CONTROLLER_PUBLIC __attribute__((visibility("default")))
#define VOLDEBOT_CONTROLLER_LOCAL __attribute__((visibility("hidden")))
#else
#define VOLDEBOT_CONTROLLER_PUBLIC
#define VOLDEBOT_CONTROLLER_LOCAL
#endif
#define VOLDEBOT_CONTROLLER_PUBLIC_TYPE
#endif

#endif  // VISIBILITY_CONTROL_H_
