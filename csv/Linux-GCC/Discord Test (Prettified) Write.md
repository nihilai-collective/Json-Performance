
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 24864.7 | 0.218319 | 364.224ms | 94370 | 2560 | 159854 | 3619.51 | 0.511367 | 0.0988121 | 1(Win) | true |
| Glaze | 5086.02 | 0.137492 | 1781.98ms | 94370 | 2560 | 1.51534e+06 | 17695.2 | 0.260106 | 0.48604 | 2(Loss) | true |
| simdjson (reflection) | 528.65 | 0.156642 | 8986.45ms | 94370 | 320 | 2.27561e+07 | 170242 | 0.0631248 | 4.68189 | 3(Loss) | true |
