
class Cashier {
public:
    int n;
    int discount;

    // just so that kisi particular product ka price constant time mein mil jae
    unordered_map<int, int> mp; // product_id -> price
    // Why unordered_map?
    // - Product IDs are not necessarily continuous.
    // - So unordered_map helps us find the price using product ID
    // in O(1) average time.

    int customer_number = 0;

    // ye constructor hai
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {

        // cashier wale mein global wale ko assign kar de re hai
        this->n = n;
        this->discount = discount;

        // har product ki ID aur uski price ko map mein store kar lenge
        for (int i = 0; i < products.size(); i++) {
            int id = products[i];
            int price = prices[i];

            mp[id] = price;
        }
    }

    double getBill(vector<int> product, vector<int> amount) {

        // taaki pata rahe kon se number ka customer hai
        customer_number++;

        // bill calculate karenge
        double bill = 0;

        for (int i = 0; i < product.size(); i++) {

            int id = product[i];
            int count = amount[i];

            // map se product ki price nikal kar quantity se multiply kar denge
            bill = bill + mp[id] * count;
        }

        // check karenge ki kya ye nth customer hai
        if (customer_number == n) {

            // taaki pata karte bane ki agla nth customer kon hai
            customer_number = 0;

            // 100.0 hai, not 100, taaki integer division ki wajah se
            // precision lost na ho jaaye
            bill = bill * ((100 - discount) / 100.0);
            // Why double bill?
            // - Discount apply hone ke baad bill decimal mein aa sakta hai.
            // - Isliye double use kiya hai.
        }

        return bill;

        

        // 3. Why 100.0 instead of 100?

        // 100 use karne par integer division ho sakta hai.
        // 100.0 use karne se floating-point division hota hai
        // aur decimal precision maintain rehti hai.
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
