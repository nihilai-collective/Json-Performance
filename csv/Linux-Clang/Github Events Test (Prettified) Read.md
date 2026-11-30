
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2048.17 | 0.178178 | 3805.42ms | 65103 | 1280 | 3.73411e+06 | 30313.4 | 0.200719 | 2.46592 | 7.76869 | 1.53625 | 0.00958628 | 0.000130022 | 5.8477e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1684.46 | 0.111647 | 4439.65ms | 65103 | 2560 | 4.33528e+06 | 36858.8 | 0.0271158 | 2.97852 | 9.74571 | 1.6318 | 0.0126934 | 0.000245344 | 8.97616e-05 | 2(Loss) | true |
| Glaze | 1477 | 0.0856023 | 4961.82ms | 65103 | 2560 | 3.31477e+06 | 42036 | 0.282778 | 3.42272 | 10.907 | 2.098 | 0.0235409 | 0.00011894 | 5.28429e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1158.25 | 0.0571802 | 6134.62ms | 65103 | 4890 | 4.59409e+06 | 53604.3 | 0.0505699 | 4.34174 | 12.9428 | 2.26354 | 0.0112421 | 0.000145445 | 7.02552e-05 | 4(Loss) | true |
