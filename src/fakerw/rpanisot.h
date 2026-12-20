#pragma once

RwInt8 RpAnisotGetMaxSupportedMaxAnisotropy();
RwTexture* RpAnisotTextureSetMaxAnisotropy(RwTexture* tex, RwInt8 val);
RwInt8 RpAnisotTextureGetMaxAnisotropy(RwTexture* tex);
RwBool RpAnisotPluginAttach();
