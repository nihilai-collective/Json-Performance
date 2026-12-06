
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14588.6 | 0.0379918 | 5494.23ms | 728486 | 4890 | 1.60067e+06 | 47621.9 | 0.350191 | 0.351249 | 1.8134 | 0.0990672 | 0.000622073 | 6.26674e-06 | 1.54816e-06 | 1(Win) | true |
| simdjson (stage-1) | 13997.5 | 0.0922981 | 5674.93ms | 728486 | 1280 | 2.6862e+06 | 49633.1 | 0.00396645 | 0.365039 | 1.97425 | 0.0748896 | 0.000177757 | 6.05279e-06 | 2.04083e-06 | 2(Loss) | true |
