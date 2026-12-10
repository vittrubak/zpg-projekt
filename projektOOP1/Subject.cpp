/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Subject.h"

#include <algorithm>

#include "Observer.h"

void Subject::attach(Observer* observer)
{
    if (std::find(observers.begin(), observers.end(), observer) == observers.end())
        observers.push_back(observer);
}

void Subject::detach(Observer* observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Subject::notify()
{
    for (Observer* observer : observers)
        observer->update(this);
}
