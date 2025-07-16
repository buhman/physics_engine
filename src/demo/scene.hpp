#pragma once

namespace demo {

  struct scene {
    virtual void init() = 0;
    virtual void fire() = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
  };
};
