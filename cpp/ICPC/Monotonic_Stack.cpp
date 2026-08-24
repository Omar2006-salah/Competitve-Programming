#include<bits/stdc++.h>
using namespace std;

template <typename T>
vector<T> nextSmallerRight(const vector<T>& v)
{
    int n = v.size();
    vector<T> result(n, -1);
    stack<int> st; // store indexes

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[i] < v[st.top()])
        {
            result[st.top()] = v[i];
            st.pop();
        }
        st.push(i);
    }

    return result;
}

template <typename T>
vector<T> nextGreaterRight(const vector<T>& v)
{
    int n = v.size();
    vector<T> res(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[i] > v[st.top()])
        {
            res[st.top()] = v[i];
            st.pop();
        }
        st.push(i);
    }
    return res;
}

template <typename T>
vector<T> prevSmallerLeft(const vector<T>& v)
{
    int n = v.size();
    vector<T> res(n, -1);
    stack<int> st; // indexes

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[st.top()] >= v[i])
            st.pop();

        if (!st.empty())
            res[i] = v[st.top()];

        st.push(i);
    }
    return res;
}

template <typename T>
vector<T> prevGreaterLeft(const vector<T>& v)
{
    int n = v.size();
    vector<T> res(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[st.top()] <= v[i])
            st.pop();

        if (!st.empty())
            res[i] = v[st.top()];

        st.push(i);
    }
    return res;
}