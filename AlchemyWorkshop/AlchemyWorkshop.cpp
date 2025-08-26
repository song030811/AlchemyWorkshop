#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
using namespace std;

class PotionRecipe {
public:
    string potionName;
    vector<string> ingredients;

    PotionRecipe(const string& name, const vector<string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

class RecipeManager {
private:
    vector<PotionRecipe> recipes;

public:
    PotionRecipe* addRecipe(const string& name, const vector<string>& ingredients) {
        if (name.empty()) {
            throw invalid_argument("레시피 이름이 비어있습니다.");
        }
        recipes.emplace_back(name, ingredients);
        return &recipes.back();
    }

    PotionRecipe* findRecipeByName(const string& name) {
        if (name.empty()) {
            throw invalid_argument("검색할 물약 이름이 비어있습니다.");
        }
        for (auto& recipe : recipes) {
            if (recipe.potionName == name) {
                return &recipe;
            }
        }
        throw runtime_error("해당 이름의 레시피가 존재하지 않습니다: " + name);
    }

    vector<PotionRecipe> findRecipesByIngredient(const string& ingredient) {
        if (ingredient.empty()) {
            throw invalid_argument("검색할 재료 이름이 비어있습니다.");
        }
        vector<PotionRecipe> result;
        for (const auto& recipe : recipes) {
            if (find(recipe.ingredients.begin(), recipe.ingredients.end(), ingredient) != recipe.ingredients.end()) {
                result.push_back(recipe);
            }
        }
        if (result.empty()) {
            throw runtime_error("해당 재료를 포함한 레시피가 없습니다: " + ingredient);
        }
        return result;
    }

    const vector<PotionRecipe>& getAllRecipes() const {
        return recipes;
    }
};

void displayRecipe(const PotionRecipe& recipe) {
    cout << "물약 이름: " << recipe.potionName << "\n재료: ";
    for (size_t i = 0; i < recipe.ingredients.size(); i++) {
        cout << recipe.ingredients[i];
        if (i < recipe.ingredients.size() - 1) cout << ", ";
    }
    cout << "\n--------------------------\n";
}

int main() {
    RecipeManager workshop;

    try {
		workshop.addRecipe("치유 물약", { "야생화", "물", "붉은 허브" });
        workshop.addRecipe("마나 물약", { "버섯", "물", "푸른 허브" });
        workshop.addRecipe("거인의 영약", { "진흙 버섯", "거인의 손톱", "고목 나무 수액" });
        workshop.addRecipe("투명화의 물약", { "그림자 풀", "달빛 버섯", "물" });
        workshop.addRecipe("화염 저항의 영약", { "화염초", "유황 버섯", "끓는 물" });
        workshop.addRecipe("신속의 물약", { "바람꽃", "독수리의 깃털", "물" });

        cout << "\n=== 전체 레시피 출력 ===\n";
        for (const auto& r : workshop.getAllRecipes()) {
            displayRecipe(r);
        }

        cout << "\n=== 검색 테스트 ===\n";
        auto* mana = workshop.findRecipeByName("마나 물약");
        displayRecipe(*mana);

        auto recipesWithHerb = workshop.findRecipesByIngredient("야생화");
        for (const auto& r : recipesWithHerb) {
            displayRecipe(r);
        }

    }
    catch (const exception& e) {
        cerr << "[에러] " << e.what() << "\n";
    }

    return 0;
}
