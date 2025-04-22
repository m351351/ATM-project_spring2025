/****************************************************************************
** Meta object code from reading C++ file 'pinui.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../pankkiautomaatti/pinui.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pinui.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN5PinUiE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN5PinUiE = QtMocHelpers::stringData(
    "PinUi",
    "sendPinNum",
    "",
    "PinuiTimeOut",
    "handleClick",
    "timeout",
    "on_numero1_clicked",
    "on_numero2_clicked",
    "on_numero3_clicked",
    "on_numero4_clicked",
    "on_numero5_clicked",
    "on_numero6_clicked",
    "on_numero7_clicked",
    "on_numero8_clicked",
    "on_numero9_clicked",
    "on_numero0_clicked",
    "on_Reset_clicked"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN5PinUiE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  104,    2, 0x06,    1 /* Public */,
       3,    0,  107,    2, 0x06,    3 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       4,    0,  108,    2, 0x08,    4 /* Private */,
       5,    0,  109,    2, 0x08,    5 /* Private */,
       6,    0,  110,    2, 0x08,    6 /* Private */,
       7,    0,  111,    2, 0x08,    7 /* Private */,
       8,    0,  112,    2, 0x08,    8 /* Private */,
       9,    0,  113,    2, 0x08,    9 /* Private */,
      10,    0,  114,    2, 0x08,   10 /* Private */,
      11,    0,  115,    2, 0x08,   11 /* Private */,
      12,    0,  116,    2, 0x08,   12 /* Private */,
      13,    0,  117,    2, 0x08,   13 /* Private */,
      14,    0,  118,    2, 0x08,   14 /* Private */,
      15,    0,  119,    2, 0x08,   15 /* Private */,
      16,    0,  120,    2, 0x08,   16 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    2,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject PinUi::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_ZN5PinUiE.offsetsAndSizes,
    qt_meta_data_ZN5PinUiE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN5PinUiE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<PinUi, std::true_type>,
        // method 'sendPinNum'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'PinuiTimeOut'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleClick'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'timeout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero1_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero2_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero3_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero4_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero5_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero6_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero7_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero8_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero9_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_numero0_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_Reset_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void PinUi::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PinUi *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->sendPinNum((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 1: _t->PinuiTimeOut(); break;
        case 2: _t->handleClick(); break;
        case 3: _t->timeout(); break;
        case 4: _t->on_numero1_clicked(); break;
        case 5: _t->on_numero2_clicked(); break;
        case 6: _t->on_numero3_clicked(); break;
        case 7: _t->on_numero4_clicked(); break;
        case 8: _t->on_numero5_clicked(); break;
        case 9: _t->on_numero6_clicked(); break;
        case 10: _t->on_numero7_clicked(); break;
        case 11: _t->on_numero8_clicked(); break;
        case 12: _t->on_numero9_clicked(); break;
        case 13: _t->on_numero0_clicked(); break;
        case 14: _t->on_Reset_clicked(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _q_method_type = void (PinUi::*)(QString );
            if (_q_method_type _q_method = &PinUi::sendPinNum; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _q_method_type = void (PinUi::*)();
            if (_q_method_type _q_method = &PinUi::PinuiTimeOut; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject *PinUi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PinUi::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN5PinUiE.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int PinUi::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 15;
    }
    return _id;
}

// SIGNAL 0
void PinUi::sendPinNum(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PinUi::PinuiTimeOut()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
