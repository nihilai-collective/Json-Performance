
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2351.88 | 0.145172 | 1768.62ms | 25388 | 320 | 71472.7 | 10294.7 | 0.0438444 | 2.15557 | 9.34534 | 1.63209 | 0.00325732 | 3.37266e-05 | 2.191e-05 | 1(Win) | true |
| simdjson (ondemand) | 2132.56 | 0.043714 | 1866.21ms | 25388 | 1280 | 31528.6 | 11353.4 | 0.0476061 | 2.377 | 10.0706 | 1.67105 | 0.00361644 | 1.88635e-05 | 7.4777e-06 | 2(Loss) | true |
