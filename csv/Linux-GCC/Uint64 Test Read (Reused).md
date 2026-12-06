
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1948.86 | 0.05929 | 63.9435ms | 1213 | 160 | 19.8173 | 593.581 | 0.11884 | 1.21548 | 1(Win) | true |
| simdjson (reflection) | 1179.8 | 0.0377641 | 101.001ms | 1213 | 320 | 43.8745 | 980.509 | 0.137176 | 2.04497 | 2(Loss) | true |
| Glaze | 1005.66 | 0.0759805 | 117.425ms | 1213 | 320 | 244.441 | 1150.3 | 0.112616 | 2.38848 | 3(Loss) | true |
| simdjson (ondemand) | 335.022 | 0.028349 | 351.595ms | 1213 | 40 | 38.3276 | 3452.93 | 0.0499826 | 7.33741 | 4(Loss) | true |
