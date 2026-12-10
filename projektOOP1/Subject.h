/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <vector>

class Observer;

class Subject
{
public:
    virtual ~Subject() = default;

    void attach(Observer* observer);
    void detach(Observer* observer);

protected:
    void notify();

private:
    std::vector<Observer*> observers;
};
