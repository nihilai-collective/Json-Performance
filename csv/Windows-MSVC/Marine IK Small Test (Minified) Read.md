
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 421.677 | 0.370107 | 1088.73ms | 4604 | 640 | 950485 | 10412.5 | 0.182739 | 5.85556 | 1(Win) | true |
| Jsonifier (two-stage) | 377.645 | 0.267906 | 1197.9ms | 4604 | 1280 | 1.24187e+06 | 11626.6 | 1.41106 | 6.54022 | 2(Loss) | true |
| simdjson (ondemand) | 177.054 | 0.235748 | 2492.9ms | 4604 | 1280 | 4.37489e+06 | 24798.8 | 0.344717 | 13.9668 | 3(Loss) | true |
| Glaze | 137.918 | 0.126485 | 3210.63ms | 4604 | 2560 | 4.15097e+06 | 31835.8 | 0.177493 | 17.9336 | 4(Loss) | true |
