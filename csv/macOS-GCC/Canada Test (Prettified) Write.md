
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4889.18 | 0.641837 | 8314.22ms | 6661989 | 40 | 2.78257e+09 | 1.29948e+06 | 2.71158 | 1(Win) | true |
| Glaze | 3360.59 | 0.795941 | 5969.49ms | 6661897 | 40 | 9.05709e+09 | 1.89053e+06 | 1.30207 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 320.157 | 0.688233 | 6209.22ms | 6661989 | 30 | 5.59595e+11 | 1.98445e+07 | 5.74404 | -(Loss) | false |
