
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2451.71 | 0.183413 | 3415ms | 53331 | 1280 | 1.85307e+06 | 20744.9 | 0.126471 | 2.05034 | 6.26933 | 1.19962 | 0.00904044 | 9.37541e-05 | 5.48754e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1913.87 | 0.180507 | 4010.09ms | 53331 | 1280 | 2.94533e+06 | 26574.6 | 0.0661871 | 2.61919 | 9.11055 | 1.44523 | 0.0120301 | 7.50765e-05 | 2.1959e-05 | 2(Loss) | true |
| Glaze | 1885.67 | 0.0862798 | 4075.41ms | 53331 | 2560 | 1.38639e+06 | 26972 | 0.111826 | 2.66213 | 9.39666 | 1.72411 | 0.0184397 | 5.02024e-05 | 2.12265e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1118.89 | 0.0844165 | 5849.91ms | 53331 | 2560 | 3.76945e+06 | 45456 | 0.163683 | 4.49362 | 13.5687 | 2.31225 | 0.0110297 | 5.81129e-05 | 2.77527e-05 | 4(Loss) | true |
