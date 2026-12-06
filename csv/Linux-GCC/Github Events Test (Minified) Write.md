
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15343.1 | 0.110964 | 369.289ms | 58581 | 30 | 489.752 | 3641.2 | 0.00183093 | 0.160146 | 1(Win) | true |
| simdjson (reflection) | 11371.1 | 0.0585856 | 498.259ms | 58581 | 30 | 248.547 | 4913.07 | 0.0346136 | 0.216616 | 2(Loss) | true |
| Glaze | 6663.85 | 0.148029 | 837.12ms | 58581 | 40 | 6160.5 | 8383.62 | 0.198901 | 0.370352 | 3(Loss) | true |
