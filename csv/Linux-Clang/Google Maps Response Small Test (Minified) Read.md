
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2422.44 | 0.115427 | 912.605ms | 4390 | 4890 | 19460.2 | 1728.27 | 0.219127 | 2.11026 | 9.58645 | 1.83303 | 0.00206912 | 9.26534e-05 | 5.10549e-05 | 1(Win) | true |
| Glaze | 1714.31 | 0.192301 | 987.165ms | 4390 | 30 | 661.661 | 2442.17 | 0.0600199 | 2.99973 | 13.6664 | 2.63531 | 0.00113895 | 0.000129081 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1613.25 | 0.131482 | 1035.19ms | 4390 | 2560 | 29805.8 | 2595.15 | 0.115331 | 3.1425 | 14.7744 | 2.45216 | 0.00315089 | 7.53666e-05 | 2.64272e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1059.6 | 0.118312 | 1138.04ms | 4390 | 2560 | 55941.9 | 3951.13 | 0.336933 | 4.72876 | 20.298 | 3.35262 | 0.00298717 | 0.000118166 | 4.43124e-05 | 4(Loss) | true |
