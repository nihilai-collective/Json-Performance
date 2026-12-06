
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1274.5 | 0.0303662 | 1610.75ms | 11812 | 4890 | 35225.3 | 8838.58 | 0.14631 | 4.03712 | 18.4827 | 3.40341 | 0.00616404 | 4.6104e-05 | 1.53392e-05 | 1(Win) | true |
| simdjson (ondemand) | 1020.45 | 0.0294229 | 1824.19ms | 11812 | 2560 | 27006.8 | 11039.1 | 0.206857 | 5.00923 | 20.3886 | 3.54775 | 0.00895901 | 4.2892e-05 | 1.67666e-05 | 2(Loss) | true |
