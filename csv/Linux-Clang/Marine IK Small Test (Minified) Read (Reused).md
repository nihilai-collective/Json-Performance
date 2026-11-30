
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1055.89 | 0.146472 | 1251.13ms | 4604 | 4890 | 181404 | 4158.29 | 0.0415486 | 4.85224 | 19.9922 | 4.23317 | 0.00588845 | 0.000181535 | 9.98954e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 851.245 | 0.101858 | 1354.23ms | 4604 | 4890 | 134977 | 5158 | 0.029594 | 5.94627 | 25.4031 | 5.01553 | 0.00521841 | 8.67033e-05 | 3.57562e-05 | 2(Loss) | true |
| Glaze | 767.989 | 0.254302 | 1412.39ms | 4604 | 320 | 67641.3 | 5717.16 | 0.129158 | 6.59473 | 29.0306 | 5.78975 | 0.00521625 | 4.27617e-05 | 5.43006e-06 | 3(Loss) | true |
| simdjson (ondemand) | 546.478 | 0.0867457 | 1648.48ms | 4604 | 4890 | 237537 | 8034.58 | 0.194929 | 9.19975 | 37.5989 | 6.53186 | 0.00574316 | 0.000161858 | 7.13348e-05 | 4(Loss) | true |
