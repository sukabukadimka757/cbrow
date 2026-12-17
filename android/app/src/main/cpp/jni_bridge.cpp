#include <jni.h>
#include <string>
#include "browser_core.hpp"

extern "C" JNIEXPORT jstring JNICALL
Java_com_cppbrowser_app_MainActivity_nativeNormalizeUrl(
        JNIEnv* env,
        jobject /* this */,
        jstring rawInput) {
    if (rawInput == nullptr) {
        return env->NewStringUTF(BrowserCore::getHomeUrl().c_str());
    }
    const char* chars = env->GetStringUTFChars(rawInput, nullptr);
    std::string input = chars ? std::string(chars) : "";
    if (chars) {
        env->ReleaseStringUTFChars(rawInput, chars);
    }
    std::string normalized = BrowserCore::normalizeUrl(input);
    return env->NewStringUTF(normalized.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_cppbrowser_app_MainActivity_nativeGetHomeUrl(
        JNIEnv* env,
        jobject /* this */) {
    return env->NewStringUTF(BrowserCore::getHomeUrl().c_str());
}
