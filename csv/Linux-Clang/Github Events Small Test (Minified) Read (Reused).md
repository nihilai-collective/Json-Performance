
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2926.39 | 0.238379 | 797.582ms | 1691 | 4890 | 8438.57 | 551.076 | 0.267894 | 1.85936 | 5.7605 | 1.04435 | 0.00128625 | 0.000100254 | 3.51917e-05 | 1(Win) | true |
| Glaze | 2358.07 | 0.165871 | 809.351ms | 1691 | 4890 | 6292.5 | 683.892 | 0.247018 | 2.27263 | 8.70373 | 1.56239 | 0.000741929 | 0.000100375 | 3.19265e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2130.96 | 0.287099 | 816.507ms | 1691 | 4890 | 23083.9 | 756.779 | 0.110513 | 2.50158 | 9.02247 | 1.36606 | 0.000596808 | 8.7677e-05 | 1.24562e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1545.93 | 0.195163 | 848.276ms | 1691 | 4890 | 20268.2 | 1043.17 | 0.0582696 | 3.40378 | 11.0544 | 1.71437 | 0.00143173 | 0.000128069 | 2.57589e-05 | 4(Loss) | true |
