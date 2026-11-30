
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 7142.82 | 0.177001 | 41.7808ms | 2889 | 80 | 37.2905 | 385.725 | 0.0194401 | 0.321149 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 7115.33 | 0.0885019 | 41.8423ms | 2889 | 320 | 37.5803 | 387.216 | 0.0314648 | 0.322956 | 1(Tie) | true |
| simdjson (ondemand) | 6560.11 | 0.161538 | 45.7936ms | 2889 | 80 | 36.8226 | 419.988 | 0.0862377 | 0.352977 | 3(Loss) | true |
| simdjson (reflection) | 6414.8 | 0.0539917 | 45.873ms | 2889 | 640 | 34.4163 | 429.502 | 0.0673472 | 0.361286 | 4(Loss) | true |
| Glaze | 3106.77 | 0.0708496 | 94.3295ms | 2889 | 160 | 63.1642 | 886.825 | 0.0564127 | 0.772687 | 5(Loss) | true |
