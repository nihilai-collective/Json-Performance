
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2151.43 | 0.055225 | 8530.66ms | 360584 | 1280 | 9.97331e+06 | 159838 | 0.0136614 | 2.34961 | 8.06797 | 1.39505 | 0.0113809 | 0.00011578 | 1.12144e-05 | 1(Win) | true |
| simdjson (ondemand) | 2077.57 | 0.0695189 | 8854.41ms | 360584 | 1280 | 1.69479e+07 | 165520 | 0.0892812 | 2.42593 | 8.60497 | 1.36727 | 0.0101362 | 0.00194757 | 1.25296e-05 | 2(Loss) | true |
