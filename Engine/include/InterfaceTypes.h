#ifndef _MYRIAD_INTERFACETYPES_H_
#define _MYRIAD_INTERFACETYPES_H_

#include "CoreTypes.h"    //Colour, WindowConfig, Vector2, Rect2D
#include "EngineConfig.h" //MYR_API, cereal

namespace Myriad
{

    class IProvider
    {
      public:
        virtual bool Init() = 0;
        virtual bool Shutdown() = 0;
    };

    class AssetProvider; // fwd declarre
    class Asset; // fwd declare
    class Texture2D; // fwd declare
    class Font; // fwd declare

    class MYR_API IAssetManager
    {
      public:
        IAssetManager() = default;
        virtual ~IAssetManager() = 0;
        virtual AssetID_t GenerateID() = 0;
        // These are not the correct fn signatures.
        // We actually want the ones below, but lets
        // just start with this, and once we have
        // allocators and the ability to return
        // ids, we can change the interface to be more correct.

        virtual Texture2D GetTexture(std::string path) = 0;
        virtual Font GetFont(std::string path) = 0;

        virtual std::shared_ptr<AssetProvider> GetTextureProvider() = 0;
        virtual std::shared_ptr<AssetProvider> GetFontProvider() = 0;

        // virtual TexHandle_T GetTexture(std::string path) = 0;
        // virtual void *GetTexturePointer(MYR_ID_t handle) = 0;
        // virtual void ReleaseTexture(TexHandle_T) = 0;
        // virtual FontHandle_T GetFont(std::string path) = 0;
        // virtual void *GetFontPointer(MYR_ID_t handle) = 0;
        // virtual void ReleaseFont(FontHandle_T) = 0;
    };
    inline IAssetManager::~IAssetManager() = default; // define ~AssetManager


    class MYR_API IRenderer
    {
      public:
        virtual ~IRenderer() = 0;
        virtual void ClearBackground(MyrColour colour) = 0;
        virtual void BeginFrame() = 0;
        virtual void EndFrame() = 0;
        virtual void DrawRectangle(Vector2 pos, Vector2 size,
                                   MyrColour colour) = 0;
        virtual void DrawCircle(Vector2 pos, float radius,
                                MyrColour colour) = 0;

        virtual void DrawTexture(AssetID_t tex_asset, Vector2 pos,
                                 MyrColour colour) = 0;
        virtual void DrawTexture(AssetID_t tex_asset, Rect2D rect, Vector2 pos,
                                 MyrColour colour) = 0;

        virtual void DrawText(AssetID_t font_asset_id, std::string text, Vector2 pos,
                              int size, MyrColour colour) = 0;
    };

    // An interface for windows
    class MYR_API IWindow
    {
      public:
        virtual ~IWindow() = 0;
        virtual bool Open(WindowConfig config, const std::string &title) = 0;
        virtual void SetFPS(int fps) = 0;
        virtual bool Close() = 0;

        virtual WindowState_t GetWindowState() = 0;
        virtual bool WasResized() = 0;
        virtual Vector2 GetDimensions() = 0;

        // Ask about single property flag
        virtual bool WindowHasProp(WindowPropFlags_t prop_flag) = 0;
        // Set a property flag
        virtual bool WindowSetProp(WindowPropFlags_t prop_flag, bool val) = 0;
        // Get all properties
        virtual WindowProps_t GetWindowProps() = 0;

        virtual bool Minimise() = 0;
        virtual bool Restore() = 0;
        virtual bool Maximise() = 0;
        virtual bool ToggleFullscreen() = 0;
        virtual bool ToggleBorderlessWindowed() = 0;
    };

} // namespace Myriad

#endif
