
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 718.087 | 0.852451 | 5690.14ms | 2251027 | 40 | 2.59781e+10 | 2.98954e+06 | 5.48261 | -(Win) | false |
| simdjson (reflection) STATISTICAL TIE | 667.513 | 0.842661 | 5792.72ms | 2251027 | 80 | 5.8754e+10 | 3.21604e+06 | 1.68677 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 660.498 | 1.04323 | 5906.18ms | 2251027 | 40 | 4.59871e+10 | 3.2502e+06 | 0.492401 | 2(Tie) | true |
| Jsonifier (two-stage) | 566.67 | 1.17347 | 6312.26ms | 2251027 | 40 | 7.90511e+10 | 3.78835e+06 | 1.48485 | 4(Loss) | true |
| simdjson (ondemand) | 551.258 | 0.625352 | 6619.55ms | 2251027 | 40 | 2.37225e+10 | 3.89427e+06 | 1.80841 | 5(Loss) | true |
