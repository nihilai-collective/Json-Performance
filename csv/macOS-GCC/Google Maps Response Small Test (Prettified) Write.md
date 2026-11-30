
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17320.6 | 1.59055 | 63.9501ms | 11521 | 4890 | 497802 | 634.346 | 2.37992 | 1(Win) | true |
| Glaze | 2571.21 | 0.453764 | 431.235ms | 11521 | 2560 | 962512 | 4273.2 | 0.182867 | 2(Loss) | true |
| simdjson (reflection) | 307.021 | 0.406347 | 3870.38ms | 11521 | 640 | 1.35338e+07 | 35786.8 | 0.226386 | 3(Loss) | true |
