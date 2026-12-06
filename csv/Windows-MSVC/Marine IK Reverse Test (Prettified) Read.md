
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1917.29 | 0.479258 | 5455.12ms | 7351818 | 80 | 2.45722e+10 | 3.65685e+06 | 0.853128 | 1.29129 | 1(Win) | true |
| Jsonifier | 1853.66 | 0.405861 | 5667.22ms | 7351818 | 80 | 1.88527e+10 | 3.78238e+06 | 1.42332 | 1.33562 | 2(Loss) | true |
| Glaze | 649.256 | 0.517663 | 7741.71ms | 7351818 | 40 | 1.25001e+11 | 1.07989e+07 | 1.07457 | 3.81327 | 3(Loss) | true |
| simdjson (ondemand) | 424.929 | 1.49582 | 11284.9ms | 7351818 | 40 | 2.43654e+12 | 1.64998e+07 | 1.33418 | 5.82629 | 4(Loss) | true |
