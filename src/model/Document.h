#ifndef DOCUMENT_H
#define DOCUMENT_H
#include <QColor>
#include <QImage>
#include <QString>
#include <qcolor.h>
#include <qimage.h>
#include <qkeysequence.h>

class Document {
private:
  QImage m_image;

public:
  explicit Document(int width, int height);
  QImage &image();
  const QImage &image() const;
  void setPixel(int x, int y, const QColor &color);
  void clear();
  bool save(const QString &filePath) const;
  bool load(const QString &filePath);
};

#endif // !DOCUMENT_H
