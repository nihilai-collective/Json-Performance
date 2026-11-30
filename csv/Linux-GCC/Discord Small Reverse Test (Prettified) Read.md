
----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 955.349 | 0.0360625 | 1391.93ms | 6701 | 1280 | 7448.63 | 6689.26 | 0.0432667 | 5.42619 | 22.7287 | 4.50649 | 0.00489537 | 5.67779e-05 | 1.79544e-05 | 1(Win) | true |
| simdjson (ondemand) | 302.963 | 0.0164158 | 2836.63ms | 6701 | 4890 | 58631.6 | 21093.6 | 0.0624523 | 16.7881 | 77.9317 | 16.3126 | 0.0357137 | 6.48806e-05 | 2.92665e-05 | 2(Loss) | true |
