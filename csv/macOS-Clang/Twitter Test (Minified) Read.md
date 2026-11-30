
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2359.12 | 0.232954 | 5420.5ms | 466906 | 40 | 7.73323e+06 | 188747 | 0.347742 | 1(Win) | true |
| Jsonifier (two-stage) | 1934.85 | 0.123137 | 6141.17ms | 466906 | 320 | 2.56975e+07 | 230134 | 0.274159 | 2(Loss) | true |
| Glaze | 1761.88 | 0.242991 | 6783.49ms | 466906 | 80 | 3.017e+07 | 252728 | 0.0117455 | 3(Loss) | true |
| simdjson (ondemand) | 853.272 | 0.162081 | 6906.7ms | 466906 | 30 | 2.14619e+07 | 521846 | 0.150151 | 4(Loss) | true |
