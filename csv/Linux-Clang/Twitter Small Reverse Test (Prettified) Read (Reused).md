
----
### Twitter Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1132.06 | 0.0403241 | 1042.83ms | 3770 | 320 | 524.837 | 3175.94 | 0.0249988 | 4.6078 | 19.1066 | 3.5008 | 0.00291529 | 3.89589e-05 | 1.65782e-06 | 1(Win) | true |
| simdjson (ondemand) | 498.606 | 0.032017 | 1452.74ms | 3770 | 4890 | 26063.9 | 7210.81 | 0.0527171 | 10.3401 | 49.3528 | 8.41804 | 0.00783833 | 3.16784e-05 | 8.95022e-06 | 2(Loss) | true |
