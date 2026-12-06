
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1906.03 | 0.188179 | 236.252ms | 4390 | 1280 | 21868.6 | 2196.51 | 0.0927811 | 1(Win) | true |
| Jsonifier (two-stage) | 1460.97 | 0.0729537 | 338.883ms | 4390 | 80 | 349.648 | 2865.65 | 0.111792 | 2(Loss) | true |
| Glaze | 1109.02 | 0.214913 | 393.25ms | 4390 | 30 | 1974.69 | 3775.07 | 0.11315 | 3(Loss) | true |
| simdjson (ondemand) | 896.064 | 0.093745 | 482.271ms | 4390 | 4890 | 93811.6 | 4672.25 | 0.184878 | 4(Loss) | true |
