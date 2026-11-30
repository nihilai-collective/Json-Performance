
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2589.43 | 0.63859 | 844.563ms | 2889 | 1280 | 59093.4 | 1064 | 1.09503 | 2.026 | 5.87262 | 1.05642 | 0.00139916 | 0.00011547 | 3.08281e-05 | 1(Win) | true |
| Glaze | 2351.55 | 0.23328 | 854.098ms | 2889 | 4890 | 36530 | 1171.64 | 0.339558 | 2.21391 | 8.76782 | 1.50054 | 0.000603516 | 6.9582e-05 | 1.96076e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2113.98 | 0.273486 | 867.726ms | 2889 | 4890 | 62125.8 | 1303.31 | 0.140233 | 2.4644 | 8.45414 | 1.28384 | 0.00073638 | 6.44855e-05 | 1.14672e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1021.08 | 0.14222 | 1007.28ms | 2889 | 4890 | 72012.7 | 2698.29 | 0.24511 | 5.00862 | 17.3925 | 2.86154 | 0.000843054 | 0.000179229 | 7.68021e-05 | 4(Loss) | true |
