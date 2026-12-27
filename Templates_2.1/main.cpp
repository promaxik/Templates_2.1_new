#include <iostream>
#include <string>
#include <algorithm>
#include <memory>

class Text {
public:
    virtual void render(const std::string& text) {
        std::cout << text;
    }

    virtual ~Text() = default;
};

class Paragraph : public Text {
private:
    std::unique_ptr<Text> inner_;

public:
    explicit Paragraph(Text* inner) : inner_(inner) {}

    void render(const std::string& text) override {
        std::cout << "<p>";
        inner_->render(text);
        std::cout << "</p>";
    }
};

class Reversed : public Text {
private:
    std::unique_ptr<Text> inner_;

public:
    explicit Reversed(Text* inner) : inner_(inner) {}

    void render(const std::string& text) override {
        std::string reversed = text;
        std::reverse(reversed.begin(), reversed.end());
        inner_->render(reversed);
    }
};

class Link : public Text {
private:
    std::unique_ptr<Text> inner_;

public:
    explicit Link(Text* inner) : inner_(inner) {}

    // Сохраняем базовую перегрузку, чтобы не было name hiding.
    using Text::render;

    // Сигнатура отличается от Text::render, поэтому override не пишем.
    void render(const std::string& url, const std::string& text) {
        std::cout << "<a href=" << url << ">";
        inner_->render(text);
        std::cout << "</a>";
    }
};

int main() {
    {
        auto text_block = new Paragraph(new Text());
        text_block->render("Hello world");
        delete text_block;
        std::cout << '\n';
    }

    {
        auto text_block = new Reversed(new Text());
        text_block->render("Hello world");
        delete text_block;
        std::cout << '\n';
    }

    {
        auto text_block = new Link(new Text());
        text_block->render("netology.ru", "Hello world");
        delete text_block;
        std::cout << '\n';
    }

    return 0;
}