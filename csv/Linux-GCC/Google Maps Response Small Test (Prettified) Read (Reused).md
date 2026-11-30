
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 3258.01 | 0.134652 | 297.804ms | 9378 | 30 | 409.886 | 2745.1 | 0.0704782 | 0.752243 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3250.7 | 0.0524048 | 297.371ms | 9378 | 80 | 166.303 | 2751.28 | 0.213082 | 0.754096 | 1(Tie) | true |
| simdjson (reflection) | 2910.48 | 0.387892 | 330.705ms | 9378 | 1280 | 181854 | 3072.88 | 0.117194 | 0.842974 | 3(Loss) | true |
| Glaze | 2722.26 | 0.232762 | 345.371ms | 9378 | 2560 | 149702 | 3285.35 | 0.172356 | 0.901866 | 4(Loss) | true |
| simdjson (ondemand) | 2410.45 | 0.145647 | 390.839ms | 9378 | 30 | 876.092 | 3710.33 | 0.062927 | 1.01924 | 5(Loss) | true |
