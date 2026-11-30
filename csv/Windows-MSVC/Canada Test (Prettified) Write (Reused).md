
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4172.73 | 0.0489551 | 9595.24ms | 6661989 | 320 | 1.77793e+08 | 1.52259e+06 | 0.0558357 | 0.72823 | 1(Win) | true |
| Glaze | 3145.32 | 0.0541804 | 6260.37ms | 6661897 | 160 | 1.91633e+08 | 2.01992e+06 | 0.0627895 | 0.96618 | 2(Loss) | true |
