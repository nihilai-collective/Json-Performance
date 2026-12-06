
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15488.5 | 0.351649 | 489.222ms | 78778 | 2560 | 744815 | 4850.6 | 0.148215 | 1(Win) | true |
| Glaze | 3299.64 | 0.178459 | 2378.9ms | 78778 | 2560 | 4.22662e+06 | 22768.7 | 1.75682 | 2(Loss) | true |
| simdjson (reflection) | 419.936 | 0.148691 | 9258.14ms | 78778 | 1280 | 9.05783e+07 | 178905 | 0.351129 | 3(Loss) | true |
