
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11934.8 | 5.48945 | 36.6321ms | 4300 | 640 | 227690 | 343.6 | 2.9976 | 1(Win) | true |
| Glaze | 2934.8 | 0.723337 | 143.095ms | 4300 | 2560 | 261517 | 1397.3 | 0.786209 | 2(Loss) | true |
| simdjson (reflection) | 382.224 | 0.286957 | 1071.11ms | 4300 | 2560 | 2.42647e+06 | 10728.8 | 0.171207 | 3(Loss) | true |
