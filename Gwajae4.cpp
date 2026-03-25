#include <iostream>
#include <string>
#include <vector>
#include <map>

// PotionRecipe class 정의
class PotionRecipe
{
public:
    // 생성자
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : name_(name), ingredients_(ingredients) {
    }

    // 물약 이름 반환
    const std::string& GetName() const
    {
        return name_;
    }

    // 재료 목록 반환
    const std::vector<std::string>& GetIngredients() const
    {
        return ingredients_;
    }

    // 특정 재료 포함 여부 확인
    bool HasIngredient(const std::string& ingredient) const
    {
        for (const std::string& item : ingredients_)
        {
            if (item == ingredient)
            {
                return true;
            }
        }
        return false;
    }

private:
    std::string name_;
    std::vector<std::string> ingredients_;
};

// RecipeManager class 정의
class RecipeManager
{
public:
    // 레시피 추가 후 내부 저장 레시피 포인터 반환
    PotionRecipe* AddRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        // 중복 이름이면 추가하지 않고 기존 레시피 반환
        PotionRecipe* existing = FindRecipeByName(name);
        if (existing != nullptr)
        {
            return existing;
        }

        recipes_.push_back(PotionRecipe(name, ingredients));
        return &recipes_.back();
    }

    // 이름으로 1개 찾기
    PotionRecipe* FindRecipeByName(const std::string& name)
    {
        for (PotionRecipe& recipe : recipes_)
        {
            if (recipe.GetName() == name)
            {
                return &recipe;
            }
        }
        return nullptr;
    }

    // const 버전 이름 검색
    const PotionRecipe* FindRecipeByName(const std::string& name) const
    {
        for (const PotionRecipe& recipe : recipes_)
        {
            if (recipe.GetName() == name)
            {
                return &recipe;
            }
        }
        return nullptr;
    }

    // 재료로 여러 개 찾기
    std::vector<PotionRecipe> FindRecipesByIngredient(const std::string& ingredient) const
    {
        std::vector<PotionRecipe> result;

        for (const PotionRecipe& recipe : recipes_)
        {
            if (recipe.HasIngredient(ingredient))
            {
                result.push_back(recipe);
            }
        }

        return result;
    }

    // 전체 레시피 반환
    const std::vector<PotionRecipe>& GetAllRecipes() const
    {
        return recipes_;
    }

private:
    std::vector<PotionRecipe> recipes_;
};

// StockManager class 정의
class StockManager
{
public:
    static constexpr int MAX_STOCK = 3;

    // 레시피 추가 시 자동으로 3개 재고 세팅
    void InitializeStock(const std::string& potionName)
    {
        potionStock_[potionName] = MAX_STOCK;
    }

    // 재고가 1개 이상이면 1개 지급
    bool DispensePotion(const std::string& potionName)
    {
        auto it = potionStock_.find(potionName);

        if (it == potionStock_.end())
        {
            return false;
        }

        if (it->second <= 0)
        {
            return false;
        }

        it->second--;
        return true;
    }

    // 공병 반환
    void ReturnPotion(const std::string& potionName)
    {
        int currentStock = GetStock(potionName);

        if (currentStock < MAX_STOCK)
        {
            potionStock_[potionName] = currentStock + 1;
        }
    }

    // 현재 재고 조회
    int GetStock(const std::string& potionName) const
    {
        auto it = potionStock_.find(potionName);

        if (it == potionStock_.end())
        {
            return 0;
        }

        return it->second;
    }

private:
    std::map<std::string, int> potionStock_;
};

// AlchemyWorkshop class 정의
class AlchemyWorkshop
{
public:
    // 레시피 추가 + 자동 재고 3개 생성
    void AddRecipe(const std::string& potionName, const std::vector<std::string>& ingredients)
    {
        PotionRecipe* addedRecipe = recipeManager_.AddRecipe(potionName, ingredients);

        // 새로 추가되었거나 기존이더라도 재고 초기화 한 번만 의도적으로 맞추고 싶으면 여기서 정책 결정
        // 여기서는 이름이 없을 때만 3으로 세팅하는 느낌으로 처리
        if (stockManager_.GetStock(addedRecipe->GetName()) == 0)
        {
            stockManager_.InitializeStock(addedRecipe->GetName());
        }
    }

    // 레시피/재고 출력
    void DisplayAllRecipes() const
    {
        const std::vector<PotionRecipe>& recipes = recipeManager_.GetAllRecipes();

        std::cout << "=== 레시피 / 재고 목록 ===\n";
        for (const PotionRecipe& recipe : recipes)
        {
            std::cout << "물약 이름: " << recipe.GetName() << "\n";
            std::cout << "재료: ";

            const std::vector<std::string>& ingredients = recipe.GetIngredients();
            for (size_t i = 0; i < ingredients.size(); ++i)
            {
                std::cout << ingredients[i];
                if (i != ingredients.size() - 1)
                {
                    std::cout << ", ";
                }
            }

            std::cout << "\n재고: " << stockManager_.GetStock(recipe.GetName()) << "\n";
            std::cout << "--------------------------\n";
        }
    }

    // 재고 조회(이름)
    int GetStockByName(const std::string& potionName) const
    {
        return stockManager_.GetStock(potionName);
    }

    // 이름으로 지급
    bool DispensePotionByName(const std::string& potionName)
    {
        const PotionRecipe* recipe = recipeManager_.FindRecipeByName(potionName);
        if (recipe == nullptr)
        {
            return false;
        }

        return stockManager_.DispensePotion(potionName);
    }

    // 해당 재료를 포함하는 레시피들 중 재고 있는 것만 지급
    std::vector<std::string> DispensePotionsByIngredient(const std::string& ingredient)
    {
        std::vector<std::string> dispensedPotions;
        std::vector<PotionRecipe> foundRecipes = recipeManager_.FindRecipesByIngredient(ingredient);

        for (const PotionRecipe& recipe : foundRecipes)
        {
            if (stockManager_.DispensePotion(recipe.GetName()))
            {
                dispensedPotions.push_back(recipe.GetName());
            }
        }

        return dispensedPotions;
    }

    // 공병 반환
    void ReturnPotionByName(const std::string& potionName)
    {
        const PotionRecipe* recipe = recipeManager_.FindRecipeByName(potionName);
        if (recipe == nullptr)
        {
            return;
        }

        stockManager_.ReturnPotion(potionName);
    }

private:
    RecipeManager recipeManager_;
    StockManager stockManager_;
};

int main()
{
    AlchemyWorkshop workshop;

    workshop.AddRecipe("Healing Potion", { "Herb", "Water" });
    workshop.AddRecipe("Mana Potion", { "Magic Water", "Crystal" });
    workshop.AddRecipe("Stamina Potion", { "Herb", "Berry" });
    workshop.AddRecipe("Fire Resistance Potion", { "Fire Flower", "Ash" });

    std::cout << "=== 초기 상태 (레시피 추가 + 재고 자동 3개) ===\n";
    workshop.DisplayAllRecipes();

    std::cout << "\n[재고 확인] Healing Potion 재고: "
        << workshop.GetStockByName("Healing Potion") << "\n";

    std::cout << "\n=== 이름으로 지급 테스트 (Healing Potion 3회 지급) ===\n";
    std::cout << "1회 지급: "
        << (workshop.DispensePotionByName("Healing Potion") ? "성공" : "실패") << "\n";
    std::cout << "2회 지급: "
        << (workshop.DispensePotionByName("Healing Potion") ? "성공" : "실패") << "\n";
    std::cout << "3회 지급: "
        << (workshop.DispensePotionByName("Healing Potion") ? "성공" : "실패") << "\n";

    std::cout << "현재 재고: "
        << workshop.GetStockByName("Healing Potion") << "\n";

    std::cout << "4회 지급(재고 없으면 실패): "
        << (workshop.DispensePotionByName("Healing Potion") ? "성공" : "실패") << "\n";

    std::cout << "\n=== 재료로 지급 테스트 (ingredient = Herb) ===\n";
    std::vector<std::string> dispensed = workshop.DispensePotionsByIngredient("Herb");

    std::cout << "지급된 물약 수: " << dispensed.size() << "\n";
    for (const std::string& name : dispensed)
    {
        std::cout << "- " << name << "\n";
    }

    std::cout << "\n=== 공병 반환 테스트 (Healing Potion) ===\n";
    workshop.ReturnPotionByName("Healing Potion");
    workshop.ReturnPotionByName("Healing Potion");
    workshop.ReturnPotionByName("Healing Potion"); // 최대 3 유지

    std::cout << "반환 후 재고(최대 3 유지): "
        << workshop.GetStockByName("Healing Potion") << "\n";

    std::cout << "\n=== 최종 상태 ===\n";
    workshop.DisplayAllRecipes();

    return 0;
}