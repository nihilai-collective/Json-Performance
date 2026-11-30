
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2085.44 | 0.289531 | 5167.41ms | 7351818 | 40 | 3.79004e+09 | 3.36199e+06 | 0.0753841 | 1.18716 | 1(Win) | true |
| Jsonifier (two-stage) | 2000.84 | 0.253182 | 5388.82ms | 7351818 | 40 | 3.14841e+09 | 3.50415e+06 | 0.431247 | 1.23735 | 2(Loss) | true |
| simdjson (ondemand) | 737.329 | 1.12823 | 6494.72ms | 7351818 | 30 | 3.45289e+11 | 9.50897e+06 | 1.62358 | 3.35766 | 3(Loss) | true |
| Glaze | 645.49 | 1.23708 | 7701.33ms | 7351818 | 40 | 7.22217e+11 | 1.08619e+07 | 0.265865 | 3.83549 | 4(Loss) | true |
