#ifndef DOCUMENT_H
#define DOCUMENT_H
#include <QColor>
#include <QImage>
#include <qcolor.h>
#include <qimage.h>

class Document {
private:
  QImage m_image;

public:
  explicit Document(int width, int height);
  QImage &image();
  const QImage &image() const;
  void setPixel(int x, int y, const QColor &color);
  void clear();
};

#endif // !DOCUMENT_H
