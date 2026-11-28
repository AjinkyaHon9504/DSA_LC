
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        int maxFactor = 0;
        int minPrice = INT_MAX;

        for (auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, item[1]);
        }

        // Count factor frequencies
        vector<int> freq(maxFactor + 1, 0);

        for (auto& item : items) {
            freq[item[0]]++;
        }

        // Calculate free-item opportunities
        vector<int> gain(maxFactor + 1, 0);

        for (int f = 1; f <= maxFactor; f++) {
            for (int j = f; j <= maxFactor; j += f) {
                gain[f] += freq[j];
            }
            gain[f]--;
        }

        // Store profitable bonus purchases
        vector<pair<int, int>> bonus;

        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            if (price < 2LL * minPrice && gain[factor] > 0) {
                bonus.push_back({price, gain[factor]});
            }
        }

        // Sort by price
        sort(bonus.begin(), bonus.end());

        long long remaining = budget;
        long long ans = 0;

        // Purchase bonus copies greedily
        for (auto& [price, cnt] : bonus) {
            long long take = min(1LL * cnt, remaining / price);

            ans += take * 2;
            remaining -= take * price;
        }

        // Spend remaining budget on cheapest item
        ans += remaining / minPrice;

        return (int)ans;
    }
};
