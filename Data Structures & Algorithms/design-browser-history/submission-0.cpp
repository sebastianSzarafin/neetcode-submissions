class BrowserHistory {
private:
    std::list<std::string> m_history;
    std::list<std::string>::iterator m_it;

public:
    BrowserHistory(string homepage) {
        m_history.emplace_back(homepage);    
        m_it = std::prev(m_history.end());
    }
    
    void visit(string url) {
        const auto end = m_history.end();
        if (m_it != end) {
            m_it = std::next(m_it);
        }
        m_history.erase(m_it, end);
        m_history.emplace_back(url);
        m_it = std::prev(m_history.end());
    }
    
    string back(int steps) {
        int i = steps;
        while (m_it != m_history.begin() && i) {
            m_it = std::prev(m_it);
            i--;
        }
        return *m_it;
    }
    
    string forward(int steps) {
        int i = steps;
        while (m_it != std::prev(m_history.end()) && i) {
            m_it = std::next(m_it);
            i--;
        }
        return *m_it;
    }
};

/**
 * Your BrowserHistory object will be instantiated and called as such:
 * BrowserHistory* obj = new BrowserHistory(homepage);
 * obj->visit(url);
 * string param_2 = obj->back(steps);
 * string param_3 = obj->forward(steps);
 */