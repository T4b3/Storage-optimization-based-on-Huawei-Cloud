#include "Object.hpp"

Object::Object(int id, int size, int tag) :
    id_(id),
    size_(size),
    tag_(tag) {

}

void Object::setID(int id) {
    id_ = id;
}

void Object::setSize(int size) {
    size_ = size;
}

void Object::setTag(int tag) {
    tag_ = tag;
}
