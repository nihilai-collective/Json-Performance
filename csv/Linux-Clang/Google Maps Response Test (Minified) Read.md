
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2549.8 | 0.105926 | 1179.93ms | 11812 | 2560 | 56063.9 | 4417.91 | 0.277322 | 1.9633 | 9.2508 | 1.74678 | 0.00414862 | 3.6741e-05 | 1.42863e-05 | 1(Win) | true |
| Glaze | 1752.54 | 0.1088 | 1379.64ms | 11812 | 2560 | 125201 | 6427.68 | 0.350458 | 2.85516 | 13.7909 | 2.67702 | 0.00236515 | 5.04982e-05 | 1.71634e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1719.82 | 0.0692171 | 1401.8ms | 11812 | 4890 | 100512 | 6550 | 0.148812 | 2.92411 | 14.4318 | 2.37509 | 0.00552658 | 5.83961e-05 | 2.77005e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1052.99 | 0.158634 | 1812.09ms | 11812 | 1280 | 368638 | 10697.9 | 0.156459 | 4.75011 | 20.3363 | 3.36572 | 0.00807838 | 4.74888e-05 | 1.89161e-05 | 4(Loss) | true |
