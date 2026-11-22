#pragma once

namespace EGP::impl::renderer {

  /// 使用 CRTP 模式实现的渲染器基类。
  class Renderer {
    void initContext(this auto& self) {
      self.initContextImpl();
    }
    auto setSurface(this auto& self, auto surface) {
      return self.setSurfaceImpl(surface);
    }

    void createTexture(this auto& self) {
      self.createTextureImpl();
    }
    void destroyTexture(this auto& self) {
      self.destroyTextureImpl();
    }
  };
}
