
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13519.3 | 0.031631 | 1312.03ms | 83958 | 1280 | 4492.13 | 5922.53 | 0.00783493 | 0.383482 | 2.04177 | 0.117452 | 2.46682e-05 | 2.18673e-06 | 1.86105e-08 | 1(Win) | true |
| simdjson (stage-1) | 12968.3 | 0.0341189 | 1329.8ms | 83958 | 80 | 355.007 | 6174.18 | 0.0287405 | 0.400384 | 2.18387 | 0.084447 | 5.79159e-05 | 2.67991e-06 | 2.97768e-07 | 2(Loss) | true |
