// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only


#ifndef SENSORFWPRESSURESENSOR_H
#define SENSORFWPRESSURESENSOR_H

#include "sensorfwsensorbase.h"
#include <QtSensors/qpressuresensor.h>

#include <pressuresensor_i.h>


class SensorfwPressureSensor : public SensorfwSensorBase
{
    Q_OBJECT

public:
    static char const * const id;
    SensorfwPressureSensor(QSensor *sensor);
protected:
    bool doConnect() override;
    QString sensorName() const override;
    void start() override;
    virtual void init();
private:
    QPressureReading m_reading;
    bool m_initDone;
private slots:
    void slotDataAvailable(const Unsigned& data);
};

#endif
