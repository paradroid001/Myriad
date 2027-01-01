#include <memory> //make_shared

#include "io/Logging.h"
#include "myriad.h" //Texture2D, AssetManager

#include "gfx/RendererProviderRaylib.h"

// For when we pull fonts and textures out of the asset manager
#include "asset/Texture2DProviderRaylib.h"
#include "asset/FontProviderRaylib.h"

namespace Myriad
{
    RendererProviderRaylib::RendererProviderRaylib(
        std::shared_ptr<IAssetManager> asset_manager) : assets_(asset_manager)
    {
        //Compile time casts of shared_ptr, since I absolutely know the asset manager
        //holds the right types (Texture2DProviderRaylib and FontProviderRaylib)
        texture2d_provider_ = std::static_pointer_cast<Texture2DProviderRaylib>(assets_->GetTextureProvider());
        font_provider_= std::static_pointer_cast<FontProviderRaylib>(assets_->GetFontProvider());
        MYR_CORE_TRACE("Render Provider Raylib constructed");
    }
    RendererProviderRaylib::~RendererProviderRaylib()
    {
        MYR_CORE_TRACE("Render Provider Raylib destroyed");
    }

    bool RendererProviderRaylib::Init() { return true; }

    bool RendererProviderRaylib::Shutdown() { return true; }

    void RendererProviderRaylib::ClearBackground(MyrColour colour)
    {
        ::ClearBackground({colour.r, colour.g, colour.b, colour.a});
    }

    void RendererProviderRaylib::BeginFrame() { ::BeginDrawing(); }

    void RendererProviderRaylib::EndFrame() { ::EndDrawing(); }

    void RendererProviderRaylib::DrawRectangle(Vector2 pos, Vector2 size,
                                               MyrColour colour)
    {
        ::DrawRectangle(pos.x, pos.y, size.x, size.y,
                        (Color){colour.r, colour.g, colour.b, colour.a});
    }

    void RendererProviderRaylib::DrawCircle(Vector2 pos, float radius,
                                            MyrColour colour)
    {
        ::DrawCircle(pos.x, pos.y, radius,
                     (Color){colour.r, colour.g, colour.b, colour.a});
    }

    void RendererProviderRaylib::DrawTexture(AssetID_t tex_asset, Vector2 pos,
                                             MyrColour colour)
    {
        
        ::Texture2D *texptr = static_cast<::Texture2D *>(
            texture2d_provider_->GetTexPtr(tex_asset));
        if (texptr == nullptr)
        {
            MYR_CORE_ERROR("Attempted to draw an invalid asset id");
            return;
        }
        ::DrawTexture(*texptr, pos.x, pos.y,
                      (Color){colour.r, colour.b, colour.g, colour.a});
    }

    void RendererProviderRaylib::DrawTexture(AssetID_t tex_asset, Rect2D rect,
                                             Vector2 pos, MyrColour colour)
    {
        ::Texture2D *texptr = static_cast<::Texture2D *>(
            texture2d_provider_->GetTexPtr(tex_asset));
        if (texptr == nullptr)
        {
            MYR_CORE_ERROR("Attempted to draw an invalid asset id");
            return;
        }
        // Draw texture using top left coords plus width and height. No zoom.
        // Assume anchor is at top left.
        ::DrawTexturePro(*texptr,
                         {rect.Left(), rect.Top(), rect.size.x, rect.size.y},
                         {pos.x, pos.y, rect.size.x, rect.size.y}, {0, 0}, 0.0f,
                         (Color){colour.r, colour.b, colour.g, colour.a});
    }

    void RendererProviderRaylib::DrawText(AssetID_t font_asset_id, std::string text,
                                          Vector2 pos, int size,
                                          MyrColour colour)
    {
        
        ::Font *fontptr = static_cast<::Font *>(font_provider_->GetFontPtr(font_asset_id));
        if (fontptr == nullptr)
        {
            MYR_CORE_ERROR("Attempted to draw text with a null font");
            return;
        }
        
        //(font->GetDataPtr());
        ::DrawTextEx(*fontptr, text.c_str(), {pos.x, pos.y}, size, 1,
                     (Color){colour.r, colour.b, colour.g, colour.a});
    }
} // namespace Myriad
