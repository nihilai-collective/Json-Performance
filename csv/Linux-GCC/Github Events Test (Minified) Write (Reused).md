
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15329.2 | 0.129234 | 367.236ms | 58581 | 4890 | 108478 | 3644.5 | 0.0566656 | 0.160363 | 1(Win) | true |
| simdjson (reflection) | 11449.1 | 0.0360003 | 496.321ms | 58581 | 80 | 246.873 | 4879.61 | 0.17772 | 0.215149 | 2(Loss) | true |
| Glaze | 7762.54 | 0.170913 | 743.634ms | 58581 | 1280 | 193672 | 7197.02 | 0.137115 | 0.317807 | 3(Loss) | true |
