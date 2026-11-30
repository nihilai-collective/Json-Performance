
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2865.56 | 0.414013 | 79.6693ms | 2158 | 2560 | 22633.5 | 718.195 | 0.246322 | 0.824173 | 1(Win) | true |
| simdjson (reflection) | 2542.9 | 0.140605 | 88.6693ms | 2158 | 160 | 207.189 | 809.325 | 0.232676 | 0.941198 | 2(Loss) | true |
| Jsonifier (two-stage) | 2515.22 | 0.123006 | 90.5385ms | 2158 | 160 | 162.078 | 818.231 | 0.182892 | 0.949974 | 3(Loss) | true |
| Glaze | 2461.52 | 0.0711082 | 91.6422ms | 2158 | 160 | 56.5531 | 836.081 | 0.081415 | 0.972472 | 4(Loss) | true |
| simdjson (ondemand) | 1798.87 | 0.101976 | 123.557ms | 2158 | 320 | 435.56 | 1144.07 | 0.140322 | 1.34337 | 5(Loss) | true |
