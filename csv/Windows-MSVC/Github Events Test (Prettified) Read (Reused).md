
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1735.58 | 0.0528573 | 4284.44ms | 65103 | 4890 | 1.74837e+06 | 35773.2 | 0.0588056 | 1.74971 | 1(Win) | true |
| Glaze | 1706.94 | 0.0809859 | 4340.48ms | 65103 | 1280 | 1.1107e+06 | 36373.4 | 0.203817 | 1.77949 | 2(Loss) | true |
| Jsonifier (two-stage) | 1617.86 | 0.0525429 | 4541.6ms | 65103 | 4890 | 1.98818e+06 | 38376 | 0.0279444 | 1.87679 | 3(Loss) | true |
| simdjson (ondemand) | 1184.78 | 0.105219 | 5824.94ms | 65103 | 1280 | 3.89157e+06 | 52404.1 | 0.0426556 | 2.56402 | 4(Loss) | true |
