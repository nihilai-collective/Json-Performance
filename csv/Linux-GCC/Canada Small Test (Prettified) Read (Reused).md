
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2242.63 | 0.0391087 | 1302.64ms | 11579 | 4890 | 18133.5 | 4923.94 | 0.132628 | 2.29442 | 10.8566 | 2.05337 | 0.00168029 | 4.55659e-05 | 2.83462e-05 | 1(Win) | true |
| Jsonifier | 2225.33 | 0.0529826 | 1305.29ms | 11579 | 160 | 1105.96 | 4962.22 | 0.0843328 | 2.335 | 10.9354 | 2.28431 | 0.00181201 | 1.99715e-05 | 3.77839e-06 | 2(Loss) | true |
| simdjson (reflection) | 2035.58 | 0.042935 | 1358.42ms | 11579 | 2560 | 13887.7 | 5424.8 | 0.161568 | 2.53831 | 10.7448 | 1.82114 | 0.00297896 | 2.38174e-05 | 9.07489e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1770.19 | 0.0294309 | 1440.66ms | 11579 | 4890 | 16482.4 | 6238.1 | 0.00949251 | 2.91252 | 11.9911 | 2.14958 | 0.00237125 | 2.84169e-05 | 1.26807e-05 | 4(Loss) | true |
| Glaze | 1630.04 | 0.0581048 | 1503.02ms | 11579 | 640 | 9916.31 | 6774.43 | 0.00689681 | 3.17796 | 13.4878 | 2.43449 | 0.00567771 | 1.12002e-05 | 2.29402e-06 | 5(Loss) | true |
