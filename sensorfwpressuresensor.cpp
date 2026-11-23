// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "sensorfwpressuresensor.h"

char const * const SensorfwPressureSensor::id("sensorfw.pressuresensor");

SensorfwPressureSensor::SensorfwPressureSensor(QSensor *sensor)
    : SensorfwSensorBase(sensor)
    , m_initDone(false)
{
    init();
    setDescription(QLatin1String("ambient pressure in pascals (Pa)"));
    setRanges();
    setReading<QPressureReading>(&m_reading);
    sensor->setDataRate(5);//set a default rate
}

void SensorfwPressureSensor::slotDataAvailable(const Unsigned& data)
{
    // sensorfw reports pascals, as QPressureReading wants them
    m_reading.setPressure(data.UnsignedData().value_);
    m_reading.setTimestamp(data.UnsignedData().timestamp_);
    newReadingAvailable();
}

bool SensorfwPressureSensor::doConnect()
{
    Q_ASSERT(m_sensorInterface);
    return QObject::connect(m_sensorInterface, SIGNAL(pressureChanged(Unsigned)),
                            this, SLOT(slotDataAvailable(Unsigned)));
}

QString SensorfwPressureSensor::sensorName() const
{
    return "pressuresensor";
}

void SensorfwPressureSensor::init()
{
    m_initDone = false;
    initSensor<PressureSensorChannelInterface>(m_initDone);
}

void SensorfwPressureSensor::start()
{
    if (reinitIsNeeded)
        init();
    SensorfwSensorBase::start();
}
