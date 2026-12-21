import assert from 'node:assert/strict';
import { Room } from '@colyseus/core';

// Exercise room messages in process. No listener or matchmaking service is started.
class PracticeRoom extends Room {
  maxClients = 2;
  players = new Map();

  onCreate() {
    this.onMessage('ready', (client, value) => {
      if (!this.players.has(client.sessionId) || typeof value !== 'boolean') return;
      this.players.set(client.sessionId, value);
      const ready = this.players.size === this.maxClients && [...this.players.values()].every(Boolean);
      for (const peer of this.clients) peer.send('ready', ready);
    });
  }

  onJoin(client) {
    this.players.set(client.sessionId, false);
  }

  onLeave(client) {
    this.players.delete(client.sessionId);
    for (const peer of this.clients) peer.send('ready', false);
  }
}

const room = new PracticeRoom();
room.onCreate();
const client = sessionId => ({
  sessionId, history: [],
  send(type, value) {
    assert.equal(type, 'ready');
    this.history.push(value);
  }
});
const a = client('driver'), b = client('passenger');
for (const peer of [a, b]) {
  room.clients.push(peer);
  room.onJoin(peer);
}
const ready = (peer, value) => room.onMessageEvents.emit('ready', peer, value);
ready(a, true);
ready(b, 'true');
ready(client('spectator'), true);
ready(b, true);
assert.deepEqual(a.history, [false, true]);
assert.deepEqual(b.history, a.history);
room.clients.pop();
room.onLeave(b);
ready(b, true);
assert.equal(room.players.size, 1);
assert.deepEqual(a.history, [false, true, false]);
console.log('Colyseus local room passed: join, readiness, invalid messages and leave.');
