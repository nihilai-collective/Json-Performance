
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7944.65 | 0.241985 | 7803.41ms | 10018896 | 30 | 2.54091e+08 | 1.20267e+06 | 0.707424 | 0.311571 | 1(Win) | true |
| Glaze | 2768.82 | 0.259079 | 5283.5ms | 9930228 | 80 | 6.28179e+09 | 3.4203e+06 | 0.173438 | 0.894055 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 331.986 | 4.00716 | 8007.79ms | 10018896 | 30 | 3.99021e+13 | 2.87806e+07 | 9.40511 | 7.45744 | -(Loss) | false |
