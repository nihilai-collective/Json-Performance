
----
### Twitter Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1086.62 | 0.0725335 | 1049.49ms | 3770 | 80 | 460.778 | 3308.74 | 0.0260741 | 4.79906 | 19.5016 | 3.60053 | 0.00355438 | 1.65782e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 489.379 | 0.0686987 | 1460.12ms | 3770 | 1280 | 32606.1 | 7346.76 | 0.106708 | 10.5208 | 49.6512 | 8.49337 | 0.00837036 | 9.2631e-05 | 5.88528e-05 | 2(Loss) | true |
