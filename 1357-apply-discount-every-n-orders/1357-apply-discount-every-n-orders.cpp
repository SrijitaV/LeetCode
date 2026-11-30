class Cashier {
public:
    int n;

    int discount;

    // just so that kisi particular product ka price constant time mein mil jae
    unordered_map<int, int> mp; // product_id -> price

    int customer_number = 0;

    // ye constructor hai
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {

        // cashier wale mein global wale ko assign kar de re hai
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            int id = products[i];
            int price = prices[i];

            mp[id] = price;
        }
    }

    double getBill(vector<int> product, vector<int> amount) {

        // taaki pata rahe kon se number ka customer hai
        customer_number++;

        // bill
        double bill = 0;

        for (int i = 0; i < product.size(); i++) {

            int id = product[i];
            int count = amount[i];

            bill = bill + mp[id] * count;
        }
        if (customer_number == n) {
            // taaki check karte bane ki agala nth customer kon hai
            customer_number = 0;

            // 100.0 hai not 100 taaki precesion lost mat hoa jaae
            bill = bill * ((100 - discount) / 100.0);
        }

        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */