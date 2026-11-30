
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3175.02 | 0.201544 | 5843.05ms | 631514 | 640 | 9.35393e+07 | 189687 | 0.054097 | 1.57967 | 5.03876 | 0.892976 | 0.00617154 | 0.00321537 | 0.000103721 | 1(Win) | true |
| Jsonifier (two-stage) | 2469.27 | 0.22319 | 7249.64ms | 631514 | 320 | 9.48263e+07 | 243902 | 0.0286878 | 2.03945 | 6.5217 | 0.938339 | 0.0134089 | 0.0099679 | 7.30783e-05 | 2(Loss) | true |
| Glaze | 2426.67 | 0.183398 | 7307.51ms | 631514 | 320 | 6.62951e+07 | 248183 | 0.190511 | 2.06049 | 7.98926 | 1.41163 | 0.00833018 | 0.00272915 | 2.93689e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1369.47 | 0.258221 | 6063.7ms | 631514 | 80 | 1.03166e+08 | 439775 | 0.429014 | 3.63315 | 13.1152 | 2.11736 | 0.00758079 | 0.0135928 | 2.91363e-05 | 4(Loss) | true |
