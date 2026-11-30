
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15286.7 | 0.227669 | 3284.31ms | 475954 | 160 | 731190 | 29692.8 | 0.107887 | 1(Win) | true |
| simdjson (reflection) | 10876 | 0.352917 | 4044.08ms | 475954 | 2560 | 5.55359e+07 | 41734.4 | 2.84222 | 2(Loss) | true |
| Glaze | 4515.93 | 0.176331 | 5660.01ms | 475954 | 160 | 5.02587e+06 | 100512 | 0.00955201 | 3(Loss) | true |
