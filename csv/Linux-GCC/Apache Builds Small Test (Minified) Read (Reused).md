
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3087.8 | 0.133115 | 91.7634ms | 2632 | 30 | 35.1276 | 812.9 | 0.00410071 | 0.777026 | 1(Win) | true |
| Jsonifier (two-stage) | 2843.95 | 0.0689894 | 97.591ms | 2632 | 80 | 29.6608 | 882.6 | 0.00283262 | 0.844833 | 2(Loss) | true |
| simdjson (ondemand) | 2175.61 | 0.122292 | 125.602ms | 2632 | 160 | 318.512 | 1153.73 | 0.00162519 | 1.11227 | 3(Loss) | true |
| simdjson (reflection) | 2165.27 | 0.0476684 | 126.296ms | 2632 | 320 | 97.7147 | 1159.24 | 0.107945 | 1.11698 | 4(Loss) | true |
| Glaze | 1841.24 | 0.112012 | 146.362ms | 2632 | 40 | 93.2692 | 1363.25 | 0.0893272 | 1.31943 | 5(Loss) | true |
