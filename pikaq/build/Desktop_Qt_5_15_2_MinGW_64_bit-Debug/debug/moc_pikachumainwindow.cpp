/****************************************************************************
** Meta object code from reading C++ file 'pikachumainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../pikachumainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pikachumainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PikachuMainWindow_t {
    QByteArrayData data[13];
    char stringdata0[234];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PikachuMainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PikachuMainWindow_t qt_meta_stringdata_PikachuMainWindow = {
    {
QT_MOC_LITERAL(0, 0, 17), // "PikachuMainWindow"
QT_MOC_LITERAL(1, 18, 21), // "onSystemTrayActivated"
QT_MOC_LITERAL(2, 40, 0), // ""
QT_MOC_LITERAL(3, 41, 33), // "QSystemTrayIcon::ActivationRe..."
QT_MOC_LITERAL(4, 75, 6), // "reason"
QT_MOC_LITERAL(5, 82, 20), // "startExternalProgram"
QT_MOC_LITERAL(6, 103, 23), // "onFunctionButtonClicked"
QT_MOC_LITERAL(7, 127, 5), // "index"
QT_MOC_LITERAL(8, 133, 16), // "updateIndicators"
QT_MOC_LITERAL(9, 150, 15), // "switchToNextGif"
QT_MOC_LITERAL(10, 166, 16), // "updateSystemInfo"
QT_MOC_LITERAL(11, 183, 24), // "onSwitchToPikachuClicked"
QT_MOC_LITERAL(12, 208, 25) // "onSwitchToShinChanClicked"

    },
    "PikachuMainWindow\0onSystemTrayActivated\0"
    "\0QSystemTrayIcon::ActivationReason\0"
    "reason\0startExternalProgram\0"
    "onFunctionButtonClicked\0index\0"
    "updateIndicators\0switchToNextGif\0"
    "updateSystemInfo\0onSwitchToPikachuClicked\0"
    "onSwitchToShinChanClicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PikachuMainWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   54,    2, 0x08 /* Private */,
       5,    2,   57,    2, 0x08 /* Private */,
       6,    1,   62,    2, 0x08 /* Private */,
       8,    0,   65,    2, 0x08 /* Private */,
       9,    0,   66,    2, 0x08 /* Private */,
      10,    0,   67,    2, 0x08 /* Private */,
      11,    0,   68,    2, 0x08 /* Private */,
      12,    0,   69,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    2,    2,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void PikachuMainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PikachuMainWindow *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onSystemTrayActivated((*reinterpret_cast< QSystemTrayIcon::ActivationReason(*)>(_a[1]))); break;
        case 1: _t->startExternalProgram((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 2: _t->onFunctionButtonClicked((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->updateIndicators(); break;
        case 4: _t->switchToNextGif(); break;
        case 5: _t->updateSystemInfo(); break;
        case 6: _t->onSwitchToPikachuClicked(); break;
        case 7: _t->onSwitchToShinChanClicked(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject PikachuMainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_PikachuMainWindow.data,
    qt_meta_data_PikachuMainWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *PikachuMainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PikachuMainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PikachuMainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int PikachuMainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
