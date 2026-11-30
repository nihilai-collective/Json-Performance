
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8301.57 | 0.511426 | 8031.78ms | 10018896 | 160 | 5.54377e+09 | 1.15096e+06 | 0.775694 | 1(Win) | true |
| Glaze | 3250.96 | 1.03521 | 9392.17ms | 9930228 | 80 | 7.2751e+10 | 2.91305e+06 | 1.04227 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 298.199 | 1.51112 | 10049ms | 10018896 | 30 | 7.03308e+12 | 3.20415e+07 | 11.436 | -(Loss) | false |
