
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2392.77 | 0.229841 | 1472.76ms | 18245 | 1280 | 357561 | 7271.81 | 0.216614 | 2.10947 | 8.84577 | 1.62845 | 0.00146872 | 4.23061e-05 | 1.69995e-05 | 1(Win) | true |
| Jsonifier | 2051.12 | 0.2232 | 1595.61ms | 18245 | 2560 | 917771 | 8483.08 | 0.0582933 | 2.45407 | 9.43004 | 2.09394 | 0.00245609 | 5.80853e-05 | 2.5692e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1827.85 | 0.0990941 | 1698.85ms | 18245 | 2560 | 227795 | 9519.28 | 0.0618084 | 2.755 | 11.186 | 1.87076 | 0.00158498 | 4.42758e-05 | 2.16241e-05 | 3(Loss) | true |
| Glaze | 1788.53 | 0.213628 | 1722.32ms | 18245 | 640 | 276437 | 9728.57 | 0.153473 | 2.83079 | 11.9442 | 2.41529 | 0.00358977 | 2.06392e-05 | 7.02247e-06 | 4(Loss) | true |
