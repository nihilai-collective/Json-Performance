
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3232.41 | 1.1334 | 5408.6ms | 699405 | 40 | 2.18793e+08 | 206349 | 0.284079 | 1(Win) | true |
| Glaze | 2179.29 | 0.972909 | 8569.47ms | 699405 | 30 | 2.66007e+08 | 306065 | 0.194785 | 2(Loss) | true |
| simdjson (ondemand) | 1393.88 | 0.790572 | 6711.69ms | 767297 | 40 | 6.88996e+08 | 524973 | 0.0678178 | 3(Loss) | true |
