
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2341.61 | 0.175218 | 9906.36ms | 466906 | 80 | 8.8813e+06 | 190158 | 0.0847514 | 1(Win) | true |
| Jsonifier (two-stage) | 1908.37 | 0.181121 | 6117.61ms | 466906 | 80 | 1.42878e+07 | 233328 | 0.149783 | 2(Loss) | true |
| Glaze | 1766.04 | 0.259292 | 6513.04ms | 466906 | 40 | 1.70961e+07 | 252132 | 0.124238 | 3(Loss) | true |
| simdjson (ondemand) | 853.793 | 0.187237 | 6740.36ms | 466906 | 40 | 3.81414e+07 | 521527 | 0.320558 | 4(Loss) | true |
