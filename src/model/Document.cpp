#include "Document.h"
#include <qimage.h>
#include <qnamespace.h>

Document::Document(int width, int height) {
  m_image = QImage(width, height, QImage::Format_ARGB32);
  clear();
}

QImage &Document::image() { return m_image; }

const QImage &Document::image() const { return m_image; }

void Document::setPixel(int x, int y, const QColor &color) {
  if (x >= 0 && x < m_image.width() && y >= 0 && y < m_image.height()) {
    m_image.setPixelColor(x, y, color);
  }
}

void Document::clear() { m_image.fill(Qt::white); }

bool Document::save(const QString &filePath) const {
  return m_image.save(filePath);
}

bool Document::load(const QString &filePath) {
  QImage loadedImage;

  if (!loadedImage.load(filePath)) {
    return false;
  }
  loadedImage = loadedImage.convertToFormat(QImage::Format_ARGB32);

  if (loadedImage.isNull()) {
    return false;
  }

  m_image = loadedImage;

  return true;
}
