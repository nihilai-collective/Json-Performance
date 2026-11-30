
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2001.49 | 0.0315671 | 4750.92ms | 83958 | 1280 | 204125 | 40004.5 | 0.08694 | 2.52966 | 10.8899 | 1.99995 | 0.00486152 | 2.47799e-05 | 1.53816e-05 | 1(Win) | true |
| simdjson (ondemand) | 1732.22 | 0.0390005 | 5352.32ms | 83958 | 2560 | 831954 | 46223.1 | 0.108557 | 2.9162 | 11.794 | 1.92397 | 0.009375 | 3.48249e-05 | 2.22023e-05 | 2(Loss) | true |
