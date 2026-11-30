
----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1526.01 | 0.0484581 | 2326.52ms | 25388 | 1280 | 75663.3 | 15866.1 | 0.0646399 | 3.33283 | 14.6679 | 2.8884 | 0.00687428 | 1.99405e-05 | 1.00318e-05 | 1(Win) | true |
| simdjson (ondemand) | 1478.1 | 0.282148 | 2381.4ms | 25388 | 30 | 64080 | 16380.4 | 0.0177073 | 3.42294 | 15.8539 | 2.83878 | 0.00667638 | 2.75721e-05 | 5.25183e-06 | 2(Loss) | true |
