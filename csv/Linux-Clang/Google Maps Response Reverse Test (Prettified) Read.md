
----
### Google Maps Response Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1485.58 | 0.0261404 | 2352.77ms | 25388 | 4890 | 88756.6 | 16298 | 0.171748 | 3.42316 | 14.6812 | 2.89924 | 0.00731458 | 1.53688e-05 | 4.30134e-06 | 1(Win) | true |
| simdjson (ondemand) | 1478.12 | 0.0208421 | 2372.01ms | 25388 | 4890 | 56994.1 | 16380.2 | 0.0867936 | 3.45599 | 15.9059 | 2.84816 | 0.00742034 | 1.83331e-05 | 6.17814e-06 | 2(Loss) | true |
