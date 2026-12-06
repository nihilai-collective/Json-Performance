
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1408.41 | 0.151813 | 5775.58ms | 83958 | 1280 | 9.53446e+06 | 56850.4 | 0.117634 | 1.75695 | 1(Win) | true |
| Jsonifier (two-stage) | 1323.52 | 0.0763996 | 6104.35ms | 83958 | 4890 | 1.04462e+07 | 60496.9 | 0.448393 | 1.86963 | 2(Loss) | true |
| Glaze | 1173.7 | 0.268113 | 6900.15ms | 83958 | 320 | 1.07052e+07 | 68219.1 | 0.19522 | 2.10839 | 3(Loss) | true |
| simdjson (ondemand) | 997.36 | 0.149119 | 7882.93ms | 83958 | 4890 | 7.00802e+07 | 80280.5 | 0.0846136 | 2.48132 | 4(Loss) | true |
