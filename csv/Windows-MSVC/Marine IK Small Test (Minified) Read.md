
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 474.672 | 0.157417 | 950.908ms | 4604 | 80 | 16962 | 9250 | 0.323276 | 5.19612 | 1(Win) | true |
| Jsonifier (two-stage) | 417.846 | 0.215581 | 1071.66ms | 4604 | 2560 | 1.31371e+06 | 10508 | 0.0543038 | 5.90757 | 2(Loss) | true |
| simdjson (ondemand) | 171.678 | 0.186075 | 2617.49ms | 4604 | 1280 | 2.89885e+06 | 25575.2 | 0.253265 | 14.4023 | 3(Loss) | true |
| Glaze | 150.745 | 0.412709 | 3039.97ms | 4604 | 160 | 2.31204e+06 | 29126.9 | 0.369848 | 16.4055 | 4(Loss) | true |
