struct SAM{
  struct S{
    ll len, link;
    vi next;
    S(ll l, ll k): len(l), link(k), next(26, -1) {}
  };
 
  vector<S> st;
  ll last;
  SAM(){
    st.push_back(S(0, -1));
    last = 0;
  }
 
  void extend(char c){
    ll cur = sz(st); c -= 'a';
    st.push_back(S(st[last].len+1, 0));
 
    ll p = last;
    while(p!=-1 and st[p].next[c]==-1){
      st[p].next[c] = cur;
      p = st[p].link;
    }
 
    if(p==-1) st[cur].link = 0;
    else{
      ll q = st[p].next[c];
      if(st[p].len+1 == st[q].len) st[cur].link = q;
      else{
        ll clone = sz(st);
        S cs = st[q]; cs.len = st[p].len+1;
        st.push_back(cs);
 
        while(p!=-1 and st[p].next[c]==q){
          st[p].next[c] = clone;
          p = st[p].link;
        }
        st[q].link = st[cur].link = clone;
      }
    }
    last = cur;
  }
};