#ifndef SFML_G
   #define SFML_G
   #include "IGraphic.hpp"

   namespace Graphical
   {
      class Sfml : public Graphical::AGraphic {
      private:

      public:
         Sfml();
         ~Sfml();
         void drawSprite(const char c, std::pair<float, float> pos, std::pair<float, float> size, std::pair<int, int>grid_pos);
         void drawRect(const char c, std::pair<float, float>pos, std::pair<float, float>size);
         void drawText(const std::string& text, std::pair<int, int>pos, std::pair<int, int>size);
         void launch(Games::IGame *game);
         void setSprites(char c, const std::string& sprite);
         void setRect(char c, const std::string& sprite);
         char getChar_t();
         void setGame(Games::IGame *game_t);
         void close();
         void init(Games::IGame *game);
         void initialize(void);
      };
   }

#endif
