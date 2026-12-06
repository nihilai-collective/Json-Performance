
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4791.01 | 0.826495 | 81.858ms | 3808 | 4890 | 191924 | 758.001 | 2.69566 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4763.38 | 0.81704 | 81.8929ms | 3808 | 4890 | 189740 | 762.398 | 0.0522787 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 4612.13 | 1.54263 | 83.766ms | 3808 | 1280 | 188853 | 787.4 | 0.126839 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4476.58 | 0.733097 | 86.1932ms | 3808 | 4890 | 172955 | 811.243 | 1.32932 | 3(Tie) | true |
| Glaze | 2837.3 | 0.530371 | 127.815ms | 3808 | 4890 | 225348 | 1279.95 | 0.254378 | 5(Loss) | true |
