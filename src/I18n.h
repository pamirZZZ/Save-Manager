#pragma once

#include <QString>

// 轻量级中英文切换。源字符串为中文，英文模式下查表返回英文翻译。
namespace I18n {

QString tr(const QString& text);
QString tr(const char* text);
int language();          // 0 中文，1 English

} // namespace I18n
