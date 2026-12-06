
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1797.92 | 0.0714222 | 5107.74ms | 5373214 | 30 | 1.24313e+08 | 2.85013e+06 | 0.038539 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.29 | 0.42171 | 5503.87ms | 5373214 | 30 | 5.17528e+09 | 3.11453e+06 | 0.325706 | 2(Loss) | true |
| Glaze | 1391.57 | 0.0733652 | 6356.6ms | 5373214 | 30 | 2.18956e+08 | 3.68237e+06 | 0.0653625 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1135.71 | 1.12126 | 6723.4ms | 5373214 | 40 | 1.02379e+11 | 4.51198e+06 | 7.07574 | -(Loss) | false |
