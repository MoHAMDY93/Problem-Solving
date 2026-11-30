class Cashier {
private:
    unordered_map<int, int> mp;
    int discount;
    int count{1};
    int n;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->discount = discount;
        this->n = n;
        for (int i=0; i<products.size(); i++) {
            mp[products[i]] = prices[i];
        } 
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        // cout << discount << '\n';
        double tot = 0;
        for (int i=0; i<product.size(); i++) {
            cout << mp[product[i]] << ' ' << amount[i] << '\n';
            tot += mp[product[i]] * amount[i];
        }
        if (count++ % n == 0)
            return tot * ((100.0 - discount) / 100);
        return tot;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */