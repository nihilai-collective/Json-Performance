
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1157.09 | 0.397749 | 79.1149ms | 905 | 1280 | 11266.6 | 745.902 | 3.75492 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1138.34 | 0.891715 | 105.851ms | 905 | 1280 | 58507.5 | 758.184 | 2.20938 | 1(Tie) | true |
| simdjson (ondemand) | 271.219 | 0.694776 | 341.147ms | 905 | 320 | 156421 | 3182.21 | 1.00867 | 3(Loss) | true |
