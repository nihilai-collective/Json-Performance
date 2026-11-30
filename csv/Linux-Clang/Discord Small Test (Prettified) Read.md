
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2561.23 | 0.22227 | 994.577ms | 6701 | 160 | 4921.12 | 2495.12 | 0.0678365 | 2.00787 | 7.91815 | 1.54731 | 0.00110898 | 3.91733e-05 | 1.11924e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2129.23 | 0.251302 | 1043.54ms | 6701 | 1280 | 72817.2 | 3001.35 | 0.224517 | 2.38382 | 9.78518 | 1.60954 | 0.00117695 | 6.93693e-05 | 2.26179e-05 | 2(Loss) | true |
| Glaze | 1892.55 | 0.110433 | 1076.03ms | 6701 | 4890 | 67997.8 | 3376.7 | 0.034271 | 2.69637 | 11.2515 | 2.21109 | 0.00142148 | 6.23171e-05 | 2.32545e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1049.14 | 0.129548 | 1352.69ms | 6701 | 2560 | 159409 | 6091.22 | 0.096961 | 4.79646 | 17.3144 | 2.84301 | 0.00218391 | 7.62479e-05 | 2.68733e-05 | 4(Loss) | true |
