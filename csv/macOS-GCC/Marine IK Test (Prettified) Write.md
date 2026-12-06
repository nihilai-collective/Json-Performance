
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6441.12 | 0.623313 | 9652.86ms | 10018896 | 30 | 2.56478e+09 | 1.4834e+06 | 4.5476 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2471.59 | 0.617406 | 5733.7ms | 9930228 | 80 | 4.47711e+10 | 3.83163e+06 | 5.17242 | -(Loss) | false |
| simdjson (reflection) DID NOT CONVERGE | 272.723 | 1.55495 | 11458.4ms | 10018896 | 30 | 8.90328e+12 | 3.50347e+07 | 12.9295 | -(Loss) | false |
