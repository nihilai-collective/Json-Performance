
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2462.54 | 0.336781 | 4612.5ms | 108313 | 2560 | 5.10894e+07 | 41946.7 | 1.52751 | 1(Win) | true |
| Jsonifier (two-stage) | 1617.33 | 0.339106 | 6891.59ms | 108313 | 1280 | 6.00409e+07 | 63868 | 4.42841 | 2(Loss) | true |
| Glaze | 1493.66 | 0.619847 | 7361.38ms | 108313 | 320 | 5.88001e+07 | 69156 | 1.33426 | 3(Loss) | true |
| simdjson (reflection) | 1134.68 | 0.718278 | 9350.37ms | 108313 | 320 | 1.36819e+08 | 91034.4 | 0.111482 | 4(Loss) | true |
| simdjson (ondemand) | 1093.52 | 0.30996 | 5027.97ms | 108313 | 1280 | 1.09731e+08 | 94461.4 | 0.840144 | 5(Loss) | true |
