
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7432.45 | 1.5418 | 8759.34ms | 10018896 | 30 | 1.17857e+10 | 1.28555e+06 | 1.11281 | 1(Win) | true |
| Glaze | 2887.17 | 0.73622 | 10286.2ms | 9930228 | 80 | 4.66531e+10 | 3.2801e+06 | 0.139703 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 307.608 | 1.00515 | 9920.03ms | 10018896 | 30 | 2.92432e+12 | 3.10615e+07 | 7.35116 | -(Loss) | false |
