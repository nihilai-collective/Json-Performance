
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 697.774 | 0.0975906 | 641.921ms | 4630 | 40 | 1525.49 | 6328 | 0.00316066 | 1(Win) | true |
| Jsonifier (two-stage) | 634.754 | 0.0638764 | 703.835ms | 4630 | 80 | 1579.51 | 6956.26 | 0.0152763 | 2(Loss) | true |
| Glaze | 491.145 | 0.0530929 | 907.027ms | 4630 | 30 | 683.495 | 8990.23 | 0.0615862 | 3(Loss) | true |
| simdjson (ondemand) | 452.857 | 0.0802337 | 979.704ms | 4630 | 2560 | 156673 | 9750.34 | 0.0265406 | 4(Loss) | true |
