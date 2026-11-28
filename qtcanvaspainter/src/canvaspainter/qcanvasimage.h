// Copyright (C) 2025 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
// Qt-Security score:significant reason:default


#ifndef QCANVASIMAGE_H
#define QCANVASIMAGE_H

#include <QtCanvasPainter/qtcanvaspainterglobal.h>
#include <QtCore/qshareddata.h>
#include <QtCore/qobjectdefs.h>
#include <QtCore/qsize.h>
#include <QtGui/qcolor.h>

QT_BEGIN_NAMESPACE

class QCanvasImagePrivate;

QT_DECLARE_QESDP_SPECIALIZATION_DTOR(QCanvasImagePrivate)

class QCanvasImage
{
    Q_GADGET_EXPORT(Q_CANVASPAINTER_EXPORT)
public:
    Q_CANVASPAINTER_EXPORT QCanvasImage();
    Q_CANVASPAINTER_EXPORT QCanvasImage(const QCanvasImage &image);
    Q_CANVASPAINTER_EXPORT ~QCanvasImage();

    Q_CANVASPAINTER_EXPORT QCanvasImage &operator=(const QCanvasImage &image);
    QCanvasImage(QCanvasImage &&other) = default;
    QT_MOVE_ASSIGNMENT_OPERATOR_IMPL_VIA_PURE_SWAP(QCanvasImage)
    void swap(QCanvasImage &other) noexcept { d.swap(other.d); }

    Q_CANVASPAINTER_EXPORT Q_IMPLICIT operator QVariant() const;

    Q_CANVASPAINTER_EXPORT int id() const;
    Q_CANVASPAINTER_EXPORT int width() const;
    Q_CANVASPAINTER_EXPORT int height() const;
    inline QSize size() const;
    Q_CANVASPAINTER_EXPORT qsizetype sizeInBytes() const;
    Q_CANVASPAINTER_EXPORT qreal devicePixelRatio() const;
    Q_CANVASPAINTER_EXPORT bool isNull() const;

    Q_CANVASPAINTER_EXPORT QColor tintColor() const;
    Q_CANVASPAINTER_EXPORT void setTintColor(QColor color);

private:
    friend Q_CANVASPAINTER_EXPORT bool comparesEqual(const QCanvasImage &lhs, const QCanvasImage &rhs) noexcept;
    Q_DECLARE_EQUALITY_COMPARABLE(QCanvasImage)
    void detach();

    QExplicitlySharedDataPointer<QCanvasImagePrivate> d;
    friend class QCanvasImagePrivate;
#ifndef QT_NO_DEBUG_STREAM
    friend Q_CANVASPAINTER_EXPORT QDebug operator<<(QDebug, const QCanvasImage &);
#endif
    friend size_t qHash(const QCanvasImage &, size_t seed) = delete;
};

Q_DECLARE_SHARED(QCanvasImage)

QSize QCanvasImage::size() const
{
    return QSize(width(), height());
}

QT_END_NAMESPACE

#endif // QCANVASIMAGE_H
